#include "../include/common.h"

std::string generate_log_message(int index) {
    std::ostringstream oss;
    
    std::string device_id = "arm_01";
    int joint_id = (index % 6) + 1;

    double joint_angle = 30.0 + index * 2.5;
    double temperature = 45.0 + index * 1.2;
    double current = 1.5 + index * 0.1;
    std::string status = "OK";
    std::string timestampp = "2026-04-21 14:30:" + std::to_string(10 + index);

    // 注入少量异常样本
    if (index == 4) {
        temperature = 85.6;   // 高温异常
    }
    if (index == 7) {
        status = "ERROR";     // 状态异常
    }
    if (index == 8) {
        joint_angle = 220.0;  // 角度越界
    }
    if (index == 9) {
        current = 3.5;        // 电流异常
    }

    oss << "device_id=" << device_id
        << ";joint_id=" << joint_id
        << ";joint_angle=" << joint_angle
        << ";temperature=" << temperature
        << ";current=" << current
        << ";status=" << status
        << ";timestamp=" << timestampp
        << "\n";

    return oss.str();
}

void run_sensor_simulator(int write_fd) {
    for(int i=0; i < LOG_COUNT; ++i) {
        std::string log = generate_log_message(i);

        ssize_t bytes_written = write(write_fd, log.c_str(), log.size());
        if (bytes_written == -1) {
            std::cerr << "sensor: write failed: " << std::strerror(errno) << std::endl;
            close(write_fd);
            return;
        }   
        std::cout << "sensor: sent log -> " << log;
        sleep(SEND_INTERVAL);
    }
    close(write_fd);
    std::cout << "sensor: finished sending logs and close write end." << std::endl;
}