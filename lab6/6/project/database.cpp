#include "database.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
std::string resultError(PGconn* connection, PGresult* result) {
    std::string message = PQresultErrorMessage(result);
    if (message.empty()) {
        message = PQerrorMessage(connection);
    }
    return message;
}
} // namespace

Database::Database(const std::string& connectionInfo)
    : connection_(PQconnectdb(connectionInfo.c_str())) {
    if (connection_ == nullptr) {
        throw std::runtime_error("Не удалось выделить память для подключения");
    }
    if (PQstatus(connection_.get()) != CONNECTION_OK) {
        throw std::runtime_error("Ошибка подключения: " +
                                 std::string(PQerrorMessage(connection_.get())));
    }
}

Result Database::query(const std::string& sql,
                       const std::vector<std::string>& parameters) {
    std::vector<const char*> values;
    values.reserve(parameters.size());
    for (const auto& parameter : parameters) {
        values.push_back(parameter.c_str());
    }

    Result result(PQexecParams(connection_.get(), sql.c_str(),
                               static_cast<int>(values.size()), nullptr,
                               values.empty() ? nullptr : values.data(),
                               nullptr, nullptr, 0));
    if (result == nullptr) {
        throw std::runtime_error("Ошибка выполнения запроса: " +
                                 std::string(PQerrorMessage(connection_.get())));
    }

    const ExecStatusType status = PQresultStatus(result.get());
    if (status != PGRES_TUPLES_OK && status != PGRES_COMMAND_OK) {
        throw std::runtime_error(resultError(connection_.get(), result.get()));
    }
    return result;
}

void Database::execute(const std::string& sql) {
    Result result(PQexec(connection_.get(), sql.c_str()));
    if (result == nullptr || PQresultStatus(result.get()) != PGRES_COMMAND_OK) {
        throw std::runtime_error(result == nullptr
            ? std::string(PQerrorMessage(connection_.get()))
            : resultError(connection_.get(), result.get()));
    }
}

void Database::executeFile(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Не удалось открыть файл: " + path);
    }
    const std::string sql((std::istreambuf_iterator<char>(input)),
                          std::istreambuf_iterator<char>());
    execute(sql);
}

void Database::resetAndSeed() {
    executeFile("schema.sql");
    executeFile("seed.sql");
    std::cout << "Схема создана, тестовые данные добавлены.\n";
}

void printResult(const PGresult* result) {
    const int columns = PQnfields(result);
    const int rows = PQntuples(result);

    for (int column = 0; column < columns; ++column) {
        std::cout << PQfname(result, column);
        if (column + 1 < columns) {
            std::cout << " | ";
        }
    }
    std::cout << '\n';

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            std::cout << (PQgetisnull(result, row, column)
                          ? "NULL" : PQgetvalue(result, row, column));
            if (column + 1 < columns) {
                std::cout << " | ";
            }
        }
        std::cout << '\n';
    }
    std::cout << "Строк: " << rows << "\n\n";
}

void Database::printQuery(const std::string& title, const std::string& sql,
                          const std::vector<std::string>& parameters) {
    std::cout << title << '\n';
    Result result = query(sql, parameters);
    printResult(result.get());
}

void Database::runQuery(int number) {
    switch (number) {
    case 1:
        printQuery(
            "1. Все бронирования с клиентами, столиками, залами и сотрудниками",
            "SELECT r.reservation_id, c.full_name AS client, "
            "h.name AS hall, t.table_number, e.full_name AS employee, "
            "r.reservation_date, r.start_time, r.end_time, r.guests_count, r.status "
            "FROM reservations r "
            "JOIN clients c ON c.client_id = r.client_id "
            "JOIN dining_tables t ON t.table_id = r.table_id "
            "JOIN halls h ON h.hall_id = t.hall_id "
            "JOIN employees e ON e.employee_id = r.employee_id "
            "ORDER BY r.reservation_date, r.start_time, r.reservation_id");
        break;
    case 2:
        printQuery(
            "2. Бронирования на 21.12.2026",
            "SELECT r.reservation_id, c.full_name, t.table_number, "
            "r.start_time, r.end_time, r.status "
            "FROM reservations r "
            "JOIN clients c ON c.client_id = r.client_id "
            "JOIN dining_tables t ON t.table_id = r.table_id "
            "WHERE r.reservation_date = $1 ORDER BY r.start_time",
            {"2026-12-21"});
        break;
    case 3:
        printQuery(
            "3. Столики вместимостью не менее четырёх человек",
            "SELECT h.name AS hall, t.table_number, t.capacity "
            "FROM dining_tables t JOIN halls h ON h.hall_id = t.hall_id "
            "WHERE t.capacity >= $1 ORDER BY t.capacity, t.table_number",
            {"4"});
        break;
    case 4:
        printQuery(
            "4. Свободные столики 21.12.2026 с 12:30 до 13:30 (от двух мест)",
            "SELECT h.name AS hall, t.table_number, t.capacity "
            "FROM dining_tables t JOIN halls h ON h.hall_id = t.hall_id "
            "WHERE t.capacity >= $4 AND NOT EXISTS ("
            "SELECT 1 FROM reservations r "
            "WHERE r.table_id = t.table_id AND r.reservation_date = $1 "
            "AND r.status = 'confirmed' AND r.start_time < $3 AND r.end_time > $2) "
            "ORDER BY t.capacity, t.table_number",
            {"2026-12-21", "12:30", "13:30", "2"});
        break;
    case 5:
        printQuery(
            "5. Количество бронирований каждого клиента",
            "SELECT c.client_id, c.full_name, COUNT(r.reservation_id) AS bookings "
            "FROM clients c LEFT JOIN reservations r ON r.client_id = c.client_id "
            "GROUP BY c.client_id, c.full_name ORDER BY bookings DESC, c.full_name");
        break;
    case 6:
        printQuery(
            "6. Среднее число гостей в подтверждённых бронированиях",
            "SELECT ROUND(AVG(guests_count)::numeric, 2) AS average_guests "
            "FROM reservations WHERE status = 'confirmed'");
        break;
    case 7:
        printQuery(
            "7. Популярность столиков по числу подтверждённых бронирований",
            "SELECT h.name AS hall, t.table_number, "
            "COUNT(r.reservation_id) AS confirmed_bookings "
            "FROM dining_tables t JOIN halls h ON h.hall_id = t.hall_id "
            "LEFT JOIN reservations r ON r.table_id = t.table_id "
            "AND r.status = 'confirmed' "
            "GROUP BY h.name, t.table_number "
            "ORDER BY confirmed_bookings DESC, h.name, t.table_number");
        break;
    case 8:
        printQuery(
            "8. Клиенты более чем с одним подтверждённым бронированием",
            "SELECT c.full_name, COUNT(r.reservation_id) AS bookings "
            "FROM clients c JOIN reservations r ON r.client_id = c.client_id "
            "WHERE r.status = 'confirmed' "
            "GROUP BY c.client_id, c.full_name HAVING COUNT(r.reservation_id) > $1 "
            "ORDER BY bookings DESC, c.full_name",
            {"1"});
        break;
    case 9:
        printQuery(
            "9. Количество бронирований по залам",
            "SELECT h.name AS hall, COUNT(r.reservation_id) AS bookings "
            "FROM halls h JOIN dining_tables t ON t.hall_id = h.hall_id "
            "LEFT JOIN reservations r ON r.table_id = t.table_id "
            "GROUP BY h.hall_id, h.name ORDER BY h.name");
        break;
    case 10:
        printQuery(
            "10. Отменённые бронирования за 20–23.12.2026",
            "SELECT r.reservation_id, c.full_name, r.reservation_date, "
            "r.start_time, r.status FROM reservations r "
            "JOIN clients c ON c.client_id = r.client_id "
            "WHERE r.status = 'cancelled' "
            "AND r.reservation_date BETWEEN $1 AND $2 "
            "ORDER BY r.reservation_date, r.start_time",
            {"2026-12-20", "2026-12-23"});
        break;
    default:
        throw std::invalid_argument("Номер запроса должен быть от 1 до 10");
    }
}

void Database::runDemoQueries() {
    for (int number = 1; number <= 10; ++number) {
        runQuery(number);
    }
}

int Database::addReservation(int clientId, int tableId, int employeeId,
                             const std::string& date, const std::string& startTime,
                             const std::string& endTime, int guests) {
    execute("BEGIN");
    try {
        Result capacity = query(
            "SELECT capacity FROM dining_tables WHERE table_id = $1 FOR UPDATE",
            {std::to_string(tableId)});
        if (PQntuples(capacity.get()) == 0) {
            throw std::runtime_error("Столик с таким идентификатором не найден");
        }
        if (guests > std::stoi(PQgetvalue(capacity.get(), 0, 0))) {
            throw std::runtime_error("Количество гостей превышает вместимость столика");
        }

        Result conflict = query(
            "SELECT reservation_id FROM reservations "
            "WHERE table_id = $1 AND reservation_date = $2 "
            "AND status = 'confirmed' AND start_time < $4 AND end_time > $3 LIMIT 1",
            {std::to_string(tableId), date, startTime, endTime});
        if (PQntuples(conflict.get()) != 0) {
            throw std::runtime_error("Столик уже забронирован на пересекающееся время");
        }

        Result inserted = query(
            "INSERT INTO reservations (client_id, table_id, employee_id, "
            "reservation_date, start_time, end_time, guests_count, status) "
            "VALUES ($1, $2, $3, $4, $5, $6, $7, 'confirmed') "
            "RETURNING reservation_id",
            {std::to_string(clientId), std::to_string(tableId),
             std::to_string(employeeId), date, startTime, endTime,
             std::to_string(guests)});
        const int id = std::stoi(PQgetvalue(inserted.get(), 0, 0));
        execute("COMMIT");
        return id;
    } catch (...) {
        Result rollback(PQexec(connection_.get(), "ROLLBACK"));
        throw;
    }
}

bool Database::cancelReservation(int reservationId) {
    Result result = query(
        "UPDATE reservations SET status = 'cancelled' "
        "WHERE reservation_id = $1 AND status = 'confirmed'",
        {std::to_string(reservationId)});
    return std::string(PQcmdTuples(result.get())) != "0";
}
