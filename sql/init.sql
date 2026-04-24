CREATE DATABASE IF NOT EXISTS robot_logs_system;
USE robot_logs_system;

CREATE TABLE IF NOT EXISTS robot_logs (
    id INT PRIMARY KEY AUTO_INCREMENT,
    device_id VARCHAR(32) NOT NULL,
    joint_id INT NOT NULL,
    joint_angle DOUBLE NOT NULL,
    temperature DOUBLE NOT NULL,
    current_value DOUBLE NOT NULL,
    status VARCHAR(16) NOT NULL,
    is_abnormal TINYINT(1) NOT NULL DEFAULT 0,
    message VARCHAR(255) NOT NULL DEFAULT '',
    created_at DATETIME NOT NULL
);
