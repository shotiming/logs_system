#include "../include/common.h"

std::vector<std::string> split_string(const std::string& s, char delimiter) {
    std::vector<std::string> result;
    std::stringstream ss(s);
    std::string item;

    while(std::getline(ss, item, delimiter)) {
        result.push_back(item);
    }
    return result;
}

bool parse_log_line(const std::string& line, SensorLog& log, std::string& error) {
    std::vector<std::string> fields = split_string(line, ';');
    std::map<std::string,std::string> kv_map;

    if(fields.empty()){
        error = "empty log line";
        return false;
    }

    for(const auto& field : fields) {
        if(field.empty()) continue;
        size_t pos = field.find('=');
        if(pos == std::string::npos) {
            error = "invalid field format: missing '=' in [" + field + "]";
            return false;
        }

        std::string key = field.substr(0, pos);
        std::string value = field.substr(pos + 1);

        if(key.empty()){
            error = "empty key in field: [" + field + "]";
            return false;
        }
        if(value.empty()){
            error = "empty value for key [" + key + "]";
            return false;
        }

        kv_map[key] = value;
    }

    std::vector<std::string> required_keys = {
        "device_id", "joint_id", "joint_angle", 
        "temperature","current", "status", "timestamp"
    };

    for(const auto& key : required_keys) {
        if(kv_map.find(key) == kv_map.end()) {
            error = "missing required key: [" + key + "]";
            return false;
        }
    }

    try {
        log.device_id = kv_map["device_id"];
        log.joint_id = std::stoi(kv_map["joint_id"]);
        log.joint_angle = std::stod(kv_map["joint_angle"]);
        log.temperature = std::stod(kv_map["temperature"]);
        log.current = std::stod(kv_map["current"]);
        log.status = kv_map["status"];
        log.timestamp = kv_map["timestamp"];
    } catch(const std::exception& e) {
        error = "data type conversion error: " + std::string(e.what());
        return false;
    }

    validate_sensor_log(log);
    return true;
}

void validate_sensor_log(SensorLog& log) {
    std::vector<std::string> abnormal_messages;

    if (log.temperature > 80.0) {
        abnormal_messages.push_back("temperature too high");
    }

    if (log.current > 3.0) {
        abnormal_messages.push_back("current too high");
    }

    if (log.joint_angle < -180.0 || log.joint_angle > 180.0) {
        abnormal_messages.push_back("joint angle out of range");
    }

    if (log.status == "ERROR") {
        abnormal_messages.push_back("device status is ERROR");
    }

    if (!abnormal_messages.empty()) {
        log.is_abnormal = true;

        std::ostringstream oss;
        for (size_t i = 0; i < abnormal_messages.size(); ++i) {
            oss << abnormal_messages[i];
            if (i != abnormal_messages.size() - 1) {
                oss << "; ";
            }
        }
        log.message = oss.str();
    } else {
        log.is_abnormal = false;
        log.message = "normal";
    }
}

void print_parsed_log(const SensorLog& log){
    std::cout << "parsed: "
              << "device_id=" << log.device_id
              << ", joint_id=" << log.joint_id
              << ", joint_angle=" << log.joint_angle
              << ", temperature=" << log.temperature
              << ", current=" << log.current
              << ", status=" << log.status
              << ", timestamp=" << log.timestamp
              << std::endl;

    if(log.is_abnormal) {
        std::cout << "abnormal: " << log.message << std::endl;
    }else{
        std::cout << "normal: " << log.message << std::endl;
    }
}