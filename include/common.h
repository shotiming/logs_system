#ifndef COMMON_H
#define COMMON_H

#include <unistd.h>
#include <sys/wait.h>

#include <cerrno>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>
#include <sstream>
#include <map>
#include <set>
#include <iostream>

class Database;

const int BUFFER_SIZE = 1024;
const int LOG_COUNT = 5;
const int SEND_INTERVAL = 1; // seconds

// -------------------- 数据结构 --------------------
struct SensorLog{
    std::string device_id;
    int joint_id = 0;
    double joint_angle = 0.0;
    double temperature = 0.0;
    double current = 0.0;
    std::string status;
    std::string timestamp;

    bool is_abnormal = false;
    std::string message;
};

// -------------------- 发送端 ----------------------
void run_sensor_simulator(int write_fd);
std::string generate_log_message(int index);

// -------------------- 接收端 ----------------------
void run_log_processor(int read_fd,Database& db);

// -------------------- 解析与校验 --------------------
std::vector<std::string> split_string(const std::string& str, char delimiter);
bool parse_log_line(const std::string& line, SensorLog& log, std::string& error);
void validate_sensor_log(SensorLog& log);
void print_parsed_log(const SensorLog& log);

#endif