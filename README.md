# Robot Arm Log System

一个基于 C++、Linux pipe 和 MySQL 的机械臂传感器日志系统。

项目模拟传感器进程持续产生机械臂运行日志，通过 Linux 匿名管道发送给日志处理进程。日志处理进程负责解析字段、进行基础异常判断，并将结果写入 MySQL，最终可通过 SQL 查询正常日志和异常日志。

---

## 项目简介

本项目实现了一条完整的小型数据链路：

- 传感器模拟器持续生成结构化日志
- 使用 Linux `pipe + fork` 完成进程间通信
- 接收端按行读取日志并解析为 `SensorLog`
- 对温度、电流、角度和状态做基础异常判断
- 将正常日志与异常日志统一写入 MySQL
- 通过 SQL 查询验证日志是否成功落库

该项目适合作为：

- C++ / Linux IPC 入门工程
- MySQL 落库实践项目
- GitHub 可展示项目
- 简历中的“多进程通信 + 日志处理 + 数据持久化”项目

---

## 技术栈

- C++17
- Linux / WSL Ubuntu
- Linux IPC：`fork` + `pipe`
- MySQL
- MySQL C API
- Makefile

---

## 系统架构

```text
sensor_simulator
      |
      |  pipe
      v
log_processor
      |
      |  parse + validate
      v
SensorLog
      |
      |  insert
      v
MySQL: robot_arm_logs

---

## 目录结构

robot-arm-log-system/
├─ include/
│  ├─ common.h
│  └─ database.h
├─ src/
│  ├─ main.cpp
│  ├─ sensor_simulator.cpp
│  ├─ log_processor.cpp
│  ├─ parser.cpp
│  └─ database.cpp
├─ sql/
│  └─ init.sql
├─ docs/
│  ├─ architecture.md
│  └─ demo-script.md
├─ scripts/
│  └─ run.sh
├─ Makefile
├─ README.md
└─ .gitignore