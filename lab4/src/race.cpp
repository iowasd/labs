#include <algorithm>
#include <atomic>
#include <barrier>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <random>
#include <semaphore>
#include <string>
#include <thread>
#include <vector>

namespace {
using Clock = std::chrono::steady_clock;

class SpinLock {
    std::atomic_flag flag_ = ATOMIC_FLAG_INIT;
public:
    void lock() {
        while (flag_.test_and_set(std::memory_order_acquire)) {
        }
    }
    void unlock() { flag_.clear(std::memory_order_release); }
};

class SpinWaitLock {
    std::atomic<bool> locked_{false};
public:
    void lock() {
        int spins = 0;
        while (true) {
            bool expected = false;
            if (locked_.compare_exchange_weak(expected, true,
                    std::memory_order_acquire, std::memory_order_relaxed)) {
                return;
            }
            if (++spins < 64) {
                for (int i = 0; i < 16; ++i) {
#if defined(__x86_64__) || defined(__i386__)
                    __builtin_ia32_pause();
#endif
                }
            } else {
                std::this_thread::yield();
            }
        }
    }
    void unlock() { locked_.store(false, std::memory_order_release); }
};

class MonitorLock {
    std::mutex mutex_;
    std::condition_variable changed_;
public:
    void lock() { mutex_.lock(); }
    void unlock() {
        mutex_.unlock();
        changed_.notify_one();
    }
};

enum class Mode { NoSync, Mutex, Semaphore, SpinLock, SpinWait, Monitor, Barrier };

struct Result {
    std::uint64_t counter;
    double milliseconds;
    std::vector<std::vector<char>> symbols;
};

Result run(Mode mode, int threadCount, int iterations) {
    std::atomic<std::uint64_t> counter{0};
    std::vector<std::vector<char>> symbols(threadCount);
    std::mutex mutex;
    std::binary_semaphore semaphore(1);
    SpinLock spinLock;
    SpinWaitLock spinWaitLock;
    MonitorLock monitor;
    std::barrier start(threadCount);
    std::vector<std::thread> threads;
    threads.reserve(threadCount);

    const auto began = Clock::now();
    for (int t = 0; t < threadCount; ++t) {
        threads.emplace_back([&, t] {
            std::mt19937 random(1000u + static_cast<unsigned>(t));
            std::uniform_int_distribution<int> ascii(33, 126);
            symbols[t].reserve(iterations);
            start.arrive_and_wait();
            for (int i = 0; i < iterations; ++i) {
                symbols[t].push_back(static_cast<char>(ascii(random)));
                auto criticalSection = [&] {
                    const auto old = counter.load(std::memory_order_relaxed);
                    counter.store(old + 1, std::memory_order_relaxed);
                };
                switch (mode) {
                    case Mode::NoSync: criticalSection(); break;
                    case Mode::Mutex:
                    case Mode::Barrier: {
                        std::lock_guard lock(mutex);
                        criticalSection();
                        break;
                    }
                    case Mode::Semaphore: {
                        semaphore.acquire();
                        criticalSection();
                        semaphore.release();
                        break;
                    }
                    case Mode::SpinLock: {
                        std::lock_guard lock(spinLock);
                        criticalSection();
                        break;
                    }
                    case Mode::SpinWait: {
                        std::lock_guard lock(spinWaitLock);
                        criticalSection();
                        break;
                    }
                    case Mode::Monitor: {
                        std::lock_guard lock(monitor);
                        criticalSection();
                        break;
                    }
                }
            }
        });
    }
    for (auto& thread : threads) thread.join();
    const double ms = std::chrono::duration<double, std::milli>(Clock::now() - began).count();
    return {counter.load(), ms, std::move(symbols)};
}

std::string name(Mode mode) {
    switch (mode) {
        case Mode::NoSync: return "Без синхронизации";
        case Mode::Mutex: return "std::mutex";
        case Mode::Semaphore: return "counting_semaphore<1>";
        case Mode::SpinLock: return "SpinLock (atomic_flag)";
        case Mode::SpinWait: return "SpinWait + yield";
        case Mode::Monitor: return "Monitor (mutex + condvar)";
        case Mode::Barrier: return "Barrier + mutex";
    }
    return {};
}
} // namespace

int main(int argc, char** argv) {
    const int threads = argc > 1 ? std::stoi(argv[1]) : 8;
    const int iterations = argc > 2 ? std::stoi(argv[2]) : 20000;
    const int repeats = argc > 3 ? std::stoi(argv[3]) : 5;
    if (threads <= 0 || iterations <= 0 || repeats <= 0) {
        std::cerr << "Аргументы должны быть положительными\n";
        return 1;
    }

    const std::vector<Mode> modes{Mode::NoSync, Mode::Mutex, Mode::Semaphore,
        Mode::SpinLock, Mode::SpinWait, Mode::Monitor, Mode::Barrier};
    const auto expected = static_cast<std::uint64_t>(threads) * iterations;
    std::cout << "Потоков: " << threads << ", инкрементов на поток: " << iterations
              << ", ожидаемый счётчик: " << expected << "\n\n";

    for (const auto mode : modes) {
        std::vector<double> times;
        std::uint64_t lastCounter = 0;
        for (int r = 0; r < repeats; ++r) {
            auto result = run(mode, threads, iterations);
            times.push_back(result.milliseconds);
            lastCounter = result.counter;
        }
        std::sort(times.begin(), times.end());
        std::cout << std::left << std::setw(27) << name(mode) << " | "
                  << std::right << std::setw(9) << std::fixed << std::setprecision(3)
                  << times[times.size() / 2] << " мс | счётчик = " << lastCounter
                  << (lastCounter == expected ? " (верно)" : " (потерянные обновления)") << '\n';
    }

    std::cout << "\nСлучайные ASCII-символы потоков (std::mutex, первые 16):\n";
    auto demo = run(Mode::Mutex, threads, 16);
    for (int t = 0; t < threads; ++t) {
        std::cout << "Поток " << t + 1 << ": ";
        for (const char c : demo.symbols[t]) std::cout << c << ' ';
        std::cout << '\n';
    }
}
