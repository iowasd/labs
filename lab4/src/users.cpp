#include <algorithm>
#include <chrono>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace {
using namespace std::chrono;
using Clock = steady_clock;

struct User {
    std::string fullName;
    std::string phone;
    year_month_day registered;

    bool operator==(const User&) const = default;
};

year_month_day parseDate(const std::string& text) {
    int y = 0, m = 0, d = 0;
    char dash1 = 0, dash2 = 0;
    std::istringstream input(text);
    input >> y >> dash1 >> m >> dash2 >> d;
    const year_month_day date{year{y}, month{static_cast<unsigned>(m)}, day{static_cast<unsigned>(d)}};
    if (!input || !input.eof() || dash1 != '-' || dash2 != '-' || !date.ok()) {
        throw std::invalid_argument("Некорректная дата: " + text);
    }
    return date;
}

std::string dateString(const year_month_day& date) {
    std::ostringstream out;
    out << static_cast<int>(date.year()) << '-' << std::setfill('0') << std::setw(2)
        << static_cast<unsigned>(date.month()) << '-' << std::setw(2)
        << static_cast<unsigned>(date.day());
    return out.str();
}

bool matches(const User& user, const year_month_day& reference, const std::regex& phonePattern) {
    const year_month_day monthAgo = reference - months{1};
    return std::regex_match(user.phone, phonePattern) && user.registered <= reference
        && sys_days{user.registered} > sys_days{monthAgo};
}

std::vector<User> sequential(const std::vector<User>& users,
        const year_month_day& reference, const std::regex& pattern) {
    std::vector<User> result;
    for (const auto& user : users) {
        if (matches(user, reference, pattern)) result.push_back(user);
    }
    return result;
}

std::vector<User> parallel(const std::vector<User>& users, int threadCount,
        const year_month_day& reference, const std::regex& pattern) {
    threadCount = std::clamp<int>(threadCount, 1, users.size());
    std::vector<std::vector<User>> parts(threadCount);
    std::vector<std::thread> threads;
    const std::size_t block = (users.size() + threadCount - 1) / threadCount;
    for (int t = 0; t < threadCount; ++t) {
        const std::size_t begin = std::min<std::size_t>(t * block, users.size());
        const std::size_t end = std::min(begin + block, users.size());
        threads.emplace_back([&, t, begin, end] {
            for (std::size_t i = begin; i < end; ++i) {
                if (matches(users[i], reference, pattern)) parts[t].push_back(users[i]);
            }
        });
    }
    for (auto& thread : threads) thread.join();
    std::vector<User> result;
    for (const auto& part : parts) result.insert(result.end(), part.begin(), part.end());
    return result;
}

std::vector<User> demoUsers() {
    return {
        {"Иванов Иван Иванович", "+7-913-555-01-01", parseDate("2026-12-20")},
        {"Петров Пётр Петрович", "+7-923-555-01-02", parseDate("2026-12-01")},
        {"Сидорова Анна Сергеевна", "+7-913-555-01-03", parseDate("2026-11-21")},
        {"Козлов Алексей Олегович", "8-913-555-01-04", parseDate("2026-12-15")},
        {"Смирнова Мария Павловна", "+7-999-555-01-05", parseDate("2026-12-10")},
        {"Волков Дмитрий Игоревич", "+7-913-555-01-06", parseDate("2026-11-20")},
        {"Новикова Елена Андреевна", "+7-913-555-01-07", parseDate("2026-12-31")},
        {"Морозов Никита Олегович", "+7-901-555-01-08", parseDate("2026-12-05")},
        {"Лебедева Ольга Ильинична", "+7-913-555-01-09", parseDate("2026-12-18")},
        {"Орлов Максим Андреевич", "+7-913-555-01-10", parseDate("2026-10-30")}
    };
}

std::vector<User> generate(std::size_t count, const year_month_day& reference) {
    std::vector<User> users;
    users.reserve(count);
    const sys_days refDay{reference};
    for (std::size_t i = 0; i < count; ++i) {
        std::ostringstream name;
        name << "Пользователь " << std::setfill('0') << std::setw(7) << i + 1;
        std::ostringstream phone;
        if (i % 4 != 0) phone << "+7-9" << std::setfill('0') << std::setw(2) << i % 100;
        else phone << "8-9" << std::setfill('0') << std::setw(2) << i % 100;
        phone << "-100-10-10";
        const year_month_day registered = year_month_day{refDay - days{static_cast<int>(i % 120)}};
        users.push_back({name.str(), phone.str(), registered});
    }
    return users;
}

void printUsers(const std::vector<User>& users, std::size_t limit) {
    for (std::size_t i = 0; i < std::min(limit, users.size()); ++i) {
        std::cout << users[i].fullName << " | " << users[i].phone << " | "
                  << dateString(users[i].registered) << '\n';
    }
    if (users.size() > limit) std::cout << "... показаны первые " << limit << " из " << users.size() << '\n';
}

template<typename Function>
double medianTime(Function function, int repeats = 7) {
    std::vector<double> times;
    for (int i = 0; i < repeats; ++i) {
        const auto began = Clock::now();
        function();
        times.push_back(duration<double, std::milli>(Clock::now() - began).count());
    }
    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}
} // namespace

int main(int argc, char** argv) {
    try {
        const std::string mode = argc > 1 ? argv[1] : "demo";
        const std::string patternText = argc > 4 ? argv[4] : R"(\+7-9\d{2}-\d{3}-\d{2}-\d{2})";
        const year_month_day reference = parseDate(argc > 5 ? argv[5] : "2026-12-21");
        const std::regex pattern(patternText, std::regex::ECMAScript);
        std::cout << "Шаблон телефона: " << patternText << "\nДата отсчёта: "
                  << dateString(reference) << "\n";

        if (mode == "demo") {
            const auto users = demoUsers();
            const auto result = sequential(users, reference, pattern);
            std::cout << "Подходящих пользователей: " << result.size() << "\n";
            printUsers(result, result.size());
            return result.size() == 5 ? 0 : 2;
        }
        if (mode != "benchmark") throw std::invalid_argument("Режим: demo или benchmark");
        const std::size_t count = argc > 2 ? std::stoull(argv[2]) : 100000;
        const int threads = argc > 3 ? std::stoi(argv[3]) : 4;
        if (count == 0 || threads <= 0) throw std::invalid_argument("N и потоки должны быть положительными");
        const auto users = generate(count, reference);
        const auto sequentialResult = sequential(users, reference, pattern);
        const auto parallelResult = parallel(users, threads, reference, pattern);
        if (sequentialResult != parallelResult) {
            std::cerr << "Ошибка: последовательный и параллельный результаты различаются\n";
            return 2;
        }
        const double sequentialMs = medianTime([&] { sequential(users, reference, pattern); });
        const double parallelMs = medianTime([&] { parallel(users, threads, reference, pattern); });
        std::cout << "Записей: " << count << ", потоков: " << threads << "\n"
                  << std::fixed << std::setprecision(3)
                  << "Последовательно: " << sequentialMs << " мс\n"
                  << "Параллельно:     " << parallelMs << " мс\n"
                  << "Ускорение:       " << sequentialMs / parallelMs << "x\n"
                  << "Совпадение результатов: да, найдено " << parallelResult.size() << "\n\n";
        printUsers(parallelResult, 10);
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
