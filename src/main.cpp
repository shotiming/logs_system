#include "../include/common.h"
#include "../include/database.h"

int main() {
    Database db("127.0.0.1", "robot_user", "123456", "robot_logs_system", 3306);

    if (!db.connect()) {
        std::cerr << "main: database connection failed, program exit." << std::endl;
        return 1;
    }

    int pipefd[2];

    // pipefd[0] -> 读端
    // pipefd[1] -> 写端
    if(pipe(pipefd) == -1) {
        std::cerr << "main: pipe creation failed: " << std::strerror(errno) << std::endl;
        return 1;
    }

    pid_t pid = fork();
    if(pid < 0) {
        std::cerr << "main: fork failed: " << std::strerror(errno) << std::endl;
        close(pipefd[0]);
        close(pipefd[1]);
        return 1;
    }

    if(pid == 0) {
        // 子进程 - 传感器模拟器
        close(pipefd[0]); // 关闭读端
        run_sensor_simulator(pipefd[1]);
        return 0;
    } else {
        // 父进程 - 日志处理器
        close(pipefd[1]); // 关闭写端
        run_log_processor(pipefd[0], db);

        int status = 0;
        waitpid(pid, &status ,0);
        std::cout << "main: child process exited normally." << std::endl;
    }
    
    db.close();
    return 0;
}