#include "../include/common.h"
#include "../include/database.h"

void run_log_processor(int read_fd, Database& db) {
    char buffer[BUFFER_SIZE];
    std::string cached_data;

    while (true) {
        ssize_t bytes_read = read(read_fd, buffer, BUFFER_SIZE - 1);

        if(bytes_read > 0) {
            buffer[bytes_read] = '\0';
            cached_data += buffer;

            size_t pos;
            while((pos = cached_data.find('\n')) != std::string::npos) {
                std::string one_line = cached_data.substr(0, pos);
                cached_data.erase(0, pos + 1);//pos+1是要删除的长度
                
                if(one_line.empty()) continue;

                std::cout << "raw: " << one_line << std::endl;

                SensorLog log;
                std::string error;
                bool ok = parse_log_line(one_line, log, error);

                if(!ok) {
                    std::cout << "parse error: " << error << std::endl;
                    std::cout << "database: skipped because parsing failed." << std::endl;
                    std::cout << "----------------------------------------" << std::endl;
                    continue;
                }
                print_parsed_log(log);

                bool inserted = db.insert_log(log);
                if (inserted) {
                    std::cout << "processor: log inserted into MySQL." << std::endl;
                } else {
                    std::cout << "processor: failed to insert log into MySQL." << std::endl;
                }

                std::cout << "----------------------------------------" << std::endl;
            
            }
        } else if (bytes_read == 0) {
            break; // EOF
        }else {
            std::cerr << "processor: read failed: " << std::strerror(errno) << std::endl;
            close(read_fd);
            break;
        }
    }

    close(read_fd);
    std::cout << "processor: detected EOF,closed read end." << std::endl;
}