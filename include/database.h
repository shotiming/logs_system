#ifndef DATABASE_H
#define DATABASE_H

#include <mysql/mysql.h>
#include <string>

#include "common.h"

class Database {
    MYSQL* conn;//一个数据库连接对象/连接句柄。

    std::string host;
    std::string user;
    std::string password;
    std::string database;
    unsigned int port;

    public:
        Database(const std::string& host,
                 const std::string& user,
                 const std::string& password,
                 const std::string& database,
                 unsigned int port = 3306);

        ~Database();

        bool connect();
        bool insert_log(const SensorLog& log);
        void close();

        bool is_connected() const;
        std::string escape_string(const std::string& input);
};
#endif