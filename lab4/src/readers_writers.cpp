#include <atomic>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {
enum class Priority { Readers, Writers };

class ReadersWriterLock {
public:
    explicit ReadersWriterLock(Priority priority) : priority_(priority) {}

    void lockShared() {
        std::unique_lock lock(mutex_);
        canRead_.wait(lock, [&] {
            return !writerActive_ && (priority_ == Priority::Readers || waitingWriters_ == 0);
        });
        ++activeReaders_;
    }

    void unlockShared() {
        std::lock_guard lock(mutex_);
        if (--activeReaders_ == 0) canWrite_.notify_all();
    }

    void lock() {
        std::unique_lock lock(mutex_);
        ++waitingWriters_;
        canWrite_.wait(lock, [&] { return !writerActive_ && activeReaders_ == 0; });
        --waitingWriters_;
        writerActive_ = true;
    }

    void unlock() {
        std::lock_guard lock(mutex_);
        writerActive_ = false;
        canRead_.notify_all();
        canWrite_.notify_all();
    }

private:
    Priority priority_;
    std::mutex mutex_;
    std::condition_variable canRead_;
    std::condition_variable canWrite_;
    int activeReaders_ = 0;
    int waitingWriters_ = 0;
    bool writerActive_ = false;
};

void run(Priority priority) {
    ReadersWriterLock rwLock(priority);
    std::mutex logMutex;
    int sharedValue = 0;
    std::atomic<long long> checksum{0};
    constexpr int readerCount = 3;
    constexpr int writerCount = 2;
    constexpr int operations = 3;
    std::vector<std::thread> threads;

    auto log = [&](const std::string& message) {
        std::lock_guard lock(logMutex);
        std::cout << message << '\n';
    };

    for (int w = 0; w < writerCount; ++w) {
        threads.emplace_back([&, w] {
            for (int i = 0; i < operations; ++i) {
                rwLock.lock();
                const int value = ++sharedValue;
                log("Писатель " + std::to_string(w + 1) + ": записал " + std::to_string(value));
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                rwLock.unlock();
            }
        });
    }
    for (int r = 0; r < readerCount; ++r) {
        threads.emplace_back([&, r] {
            for (int i = 0; i < operations; ++i) {
                rwLock.lockShared();
                const int value = sharedValue;
                checksum.fetch_add(value, std::memory_order_relaxed);
                log("Читатель " + std::to_string(r + 1) + ": прочитал " + std::to_string(value));
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                rwLock.unlockShared();
            }
        });
    }
    for (auto& thread : threads) thread.join();
    const int expected = writerCount * operations;
    std::cout << "Итоговое значение: " << sharedValue << ", контрольная сумма: " << checksum
              << ", результат: " << (sharedValue == expected ? "верно" : "ошибка") << "\n";
}
} // namespace

int main(int argc, char** argv) {
    const std::string mode = argc > 1 ? argv[1] : "both";
    if (mode == "readers" || mode == "both") {
        std::cout << "=== Приоритет читателей ===\n";
        run(Priority::Readers);
    }
    if (mode == "writers" || mode == "both") {
        std::cout << "\n=== Приоритет писателей ===\n";
        run(Priority::Writers);
    }
    if (mode != "readers" && mode != "writers" && mode != "both") {
        std::cerr << "Режим: readers, writers или both\n";
        return 1;
    }
}
