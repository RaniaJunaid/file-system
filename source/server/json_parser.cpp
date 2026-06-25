#include "json_parser.h"
#include "ofs_types.h"  
#include <sstream>
#include <iostream>

std::string parse_json_string(const std::string& json, const std::string& key) {
    std::string clean_json;
    for (char c : json) {
        if (c != ' ' && c != '\n' && c != '\r' && c != '\t') {
            clean_json += c;
        }
    }
    
    std::string search_key = "\"" + key + "\":\"";
    size_t start = clean_json.find(search_key);
    if (start == std::string::npos) {
        return "";
    }
    
    start += search_key.length();
    size_t end = clean_json.find("\"", start);
    if (end == std::string::npos) {
        return "";
    }
    
    return clean_json.substr(start, end - start);
}

int parse_json_int(const std::string& json, const std::string& key) {
    std::string clean_json;
    for (char c : json) {
        if (c != ' ' && c != '\n' && c != '\r' && c != '\t') {
            clean_json += c;
        }
    }
    
    std::string search_key = "\"" + key + "\":";
    size_t start = clean_json.find(search_key);
    if (start == std::string::npos) {
        return 0;
    }
    
    start += search_key.length();
    size_t end = clean_json.find_first_of(",}", start);
    if (end == std::string::npos) {
        return 0;
    }
    
    std::string value_str = clean_json.substr(start, end - start);
    try {
        return std::stoi(value_str);
    } catch (...) {
        return 0;
    }
}



std::string create_success_response(const std::string& operation, const std::string& request_id, 
                                   const std::map<std::string, std::string>& data) {
    std::ostringstream json;
    json << "{\"status\":\"success\",\"operation\":\"" << operation 
         << "\",\"request_id\":\"" << request_id << "\"";
    
    if (!data.empty()) {
        json << ",\"data\":{";
        bool first = true;
        for (const auto& pair : data) {
            if (!first) json << ",";
            
            std::string escaped_value = pair.second;
            size_t pos = 0;
            while ((pos = escaped_value.find("\"", pos)) != std::string::npos) {
                escaped_value.replace(pos, 1, "\\\"");
                pos += 2; 
            }
            
            json << "\"" << pair.first << "\":\"" << escaped_value << "\"";
            first = false;
        }
        json << "}";
    }
    
    json << "}";
    return json.str();
}
std::string create_error_response(const std::string& operation, const std::string& request_id, 
                                 int error_code, const std::string& error_message) {
    std::ostringstream json;
    json << "{\"status\":\"error\",\"operation\":\"" << operation 
         << "\",\"request_id\":\"" << request_id 
         << "\",\"error_code\":" << error_code 
         << ",\"error_message\":\"" << error_message << "\"}";
    return json.str();
}

std::string user_info_to_json(const UserInfo& user) {
    std::ostringstream json;
    json << "{\"username\":\"" << user.username 
         << "\",\"role\":" << static_cast<int>(user.role)
         << ",\"created_time\":" << user.created_time
         << ",\"last_login\":" << user.last_login
         << ",\"is_active\":" << static_cast<int>(user.is_active) << "}";
    return json.str();
}

std::string file_entry_to_json(const FileEntry& entry) {
    std::ostringstream json;
    json << "{\"name\":\"" << entry.name 
         << "\",\"type\":" << static_cast<int>(entry.type)
         << ",\"size\":" << entry.size
         << ",\"permissions\":" << entry.permissions
         << ",\"created_time\":" << entry.created_time
         << ",\"modified_time\":" << entry.modified_time
         << ",\"owner\":\"" << entry.owner << "\""
         << ",\"inode\":" << entry.inode << "}";
    return json.str();
}