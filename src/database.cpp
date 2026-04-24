#include "../include/database.h"

Database::Database(const std::string& host,
                   const std::string& user,
                   const std::string& password,
                   const std::string& database,
                   unsigned int port)
    : conn(nullptr), host(host), user(user), password(password), database(database), port(port) {}

Database::~Database() {
    close();
}

bool Database::connect() {
    conn = mysql_init(nullptr);
    if (conn == nullptr) {
        std::cerr << "database: mysql_init failed." << std::endl;
        return false;
    }

    if (mysql_real_connect(
            conn,
            host.c_str(),
            user.c_str(),
            password.c_str(),
            database.c_str(),
            port,
            nullptr,
            0) == nullptr) {
        std::cerr << "database: connection failed: " << mysql_error(conn) << std::endl;
        mysql_close(conn);
        conn = nullptr;
        return false;
    }

    std::cout << "database: connected successfully." << std::endl;
    return true;
}

bool Database::is_connected() const {
    return conn != nullptr;
}

//把字符串做 SQL 转义，避免引号等字符把 SQL 弄坏
std::string Database::escape_string(const std::string& input) {
    if (!conn) {
        return input;
    }

    std::string escaped;
    escaped.resize(input.size() * 2 + 1);

    unsigned long escaped_length = mysql_real_escape_string(
        conn,
        &escaped[0],
        input.c_str(),
        static_cast<unsigned long>(input.size())
    );

    escaped.resize(escaped_length);
    return escaped;
}

bool Database::insert_log(const SensorLog& log) {
    if (!conn) {
        std::cerr << "database: insert failed because database is not connected." << std::endl;
        return false;
    }

    std::string device_id = escape_string(log.device_id);
    std::string status = escape_string(log.status);
    std::string message = escape_string(log.message);
    std::string created_at = escape_string(log.timestamp);

    std::ostringstream oss;
    oss << "INSERT INTO robot_logs ("
        << "device_id, joint_id, joint_angle, temperature, current_value, "
        << "status, is_abnormal, message, created_at"
        << ") VALUES ("
        << "'" << device_id << "', "
        << log.joint_id << ", "
        << log.joint_angle << ", "
        << log.temperature << ", "
        << log.current << ", "
        << "'" << status << "', "
        << (log.is_abnormal ? 1 : 0) << ", "
        << "'" << message << "', "
        << "'" << created_at << "'"
        << ");";

    std::string sql = oss.str();

    if (mysql_query(conn, sql.c_str()) != 0) {
        std::cerr << "database: insert failed: " << mysql_error(conn) << std::endl;
        std::cerr << "database: failed sql -> " << sql << std::endl;
        return false;
    }

    std::cout << "database: insert success." << std::endl;
    return true;
}

void Database::close() {
    if (conn != nullptr) {
        mysql_close(conn);
        conn = nullptr;
        std::cout << "database: connection closed." << std::endl;
    }
}