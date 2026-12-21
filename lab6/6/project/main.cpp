#include "database.h"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
std::string connectionInfo() {
    const char* fromEnvironment = std::getenv("DATABASE_URL");
    if (fromEnvironment != nullptr) {
        return fromEnvironment;
    }
    return "host=127.0.0.1 port=5432 dbname=restaurant "
           "user=student password=student";
}

int readInt(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return std::stoi(value);
}

std::string readString(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

void addReservationInteractive(Database& database) {
    const int clientId = readInt("ID клиента: ");
    const int tableId = readInt("ID столика: ");
    const int employeeId = readInt("ID сотрудника: ");
    const std::string date = readString("Дата (ГГГГ-ММ-ДД): ");
    const std::string start = readString("Время начала (ЧЧ:ММ): ");
    const std::string end = readString("Время окончания (ЧЧ:ММ): ");
    const int guests = readInt("Количество гостей: ");

    const int id = database.addReservation(clientId, tableId, employeeId,
                                           date, start, end, guests);
    std::cout << "Бронирование добавлено, ID = " << id << "\n";
}

void menu(Database& database) {
    while (true) {
        std::cout << "\n=== Бронирование столиков в ресторане ===\n"
                  << "1. Пересоздать схему и заполнить тестовыми данными\n"
                  << "2. Выполнить один из десяти запросов\n"
                  << "3. Выполнить все десять запросов\n"
                  << "4. Добавить бронирование\n"
                  << "5. Отменить бронирование\n"
                  << "0. Выход\n";
        try {
            const int choice = readInt("Выбор: ");
            if (choice == 0) {
                break;
            }
            switch (choice) {
            case 1:
                database.resetAndSeed();
                break;
            case 2:
                database.runQuery(readInt("Номер запроса (1–10): "));
                break;
            case 3:
                database.runDemoQueries();
                break;
            case 4:
                addReservationInteractive(database);
                break;
            case 5: {
                const int id = readInt("ID бронирования: ");
                std::cout << (database.cancelReservation(id)
                    ? "Бронирование отменено.\n"
                    : "Подтверждённое бронирование с таким ID не найдено.\n");
                break;
            }
            default:
                std::cout << "Неизвестный пункт меню.\n";
            }
        } catch (const std::exception& error) {
            std::cerr << "Ошибка: " << error.what() << '\n';
        }
    }
}

void demo(Database& database) {
    std::cout << "=== Инициализация базы данных ===\n";
    database.resetAndSeed();
    std::cout << "\n=== Десять запросов ===\n\n";
    database.runDemoQueries();

    std::cout << "=== Проверка двойного бронирования ===\n";
    try {
        database.addReservation(2, 3, 2, "2026-12-21", "13:00", "15:00", 2);
        std::cout << "Ошибка теста: пересекающееся бронирование добавлено\n";
    } catch (const std::exception& error) {
        std::cout << "Ожидаемый отказ: " << error.what() << "\n\n";
    }

    std::cout << "=== Добавление и отмена бронирования ===\n";
    const int id = database.addReservation(2, 2, 2, "2026-12-24",
                                           "12:00", "14:00", 4);
    std::cout << "Добавлено бронирование ID = " << id << '\n';
    std::cout << (database.cancelReservation(id)
                  ? "Бронирование успешно отменено.\n"
                  : "Не удалось отменить бронирование.\n");
}

void help(const char* executable) {
    std::cout << "Использование:\n"
              << "  " << executable << "          интерактивное меню\n"
              << "  " << executable << " --demo  полная демонстрация\n"
              << "  " << executable << " --reset пересоздать схему и данные\n"
              << "Строку подключения можно задать переменной DATABASE_URL.\n";
}
} // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc > 1 && std::string(argv[1]) == "--help") {
            help(argv[0]);
            return 0;
        }

        Database database(connectionInfo());
        if (argc > 1 && std::string(argv[1]) == "--demo") {
            demo(database);
        } else if (argc > 1 && std::string(argv[1]) == "--reset") {
            database.resetAndSeed();
        } else if (argc == 1) {
            menu(database);
        } else {
            help(argv[0]);
            return 1;
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Критическая ошибка: " << error.what() << '\n';
        return 1;
    }
}
