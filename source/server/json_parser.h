#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include "ofs_types.h"  
#include <string>
#include <map>

struct UserInfo;
struct FileEntry;

std::string parse_json_string(const std::string& json, const std::string& key);
int parse_json_int(const std::string& json, const std::string& key);

std::string create_success_response(const std::string& operation, const std::string& request_id, 
                                   const std::map<std::string, std::string>& data = {});
std::string create_error_response(const std::string& operation, const std::string& request_id, 
                                 int error_code, const std::string& error_message);

std::string user_info_to_json(const UserInfo& user);
std::string file_entry_to_json(const FileEntry& entry);

#endif