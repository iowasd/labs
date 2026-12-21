#pragma once

#include <libpq-fe.h>

#include <memory>
#include <string>
#include <vector>

struct ConnectionDeleter {
    void operator()(PGconn* connection) const { PQfinish(connection); }
};

struct ResultDeleter {
    void operator()(PGresult* result) const { PQclear(result); }
};

using Connection = std::unique_ptr<PGconn, ConnectionDeleter>;
using Result = std::unique_ptr<PGresult, ResultDeleter>;

class Database {
public:
    explicit Database(const std::string& connectionInfo);

    void execute(const std::string& sql);
    void executeFile(const std::string& path);
    void resetAndSeed();

    void runDemoQueries();
    void runQuery(int number);

    int addReservation(int clientId, int tableId, int employeeId,
                       const std::string& date, const std::string& startTime,
                       const std::string& endTime, int guests);
    bool cancelReservation(int reservationId);

private:
    Connection connection_;

    Result query(const std::string& sql,
                 const std::vector<std::string>& parameters = {});
    void printQuery(const std::string& title, const std::string& sql,
                    const std::vector<std::string>& parameters = {});
};

void printResult(const PGresult* result);
