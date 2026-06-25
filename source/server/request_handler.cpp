
#include "request_handler.h"
#include "json_parser.h"
#include "user_ops.h"
#include "file_ops.h"
#include "dir_ops.h"
#include "info_ops.h"
#include "session_utils.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <map>

std::string handle_request(OFSInstance& fs, const std::string& request_json) {
    try {
        std::string operation = parse_json_string(request_json, "operation");
        std::string session_id = parse_json_string(request_json, "session_id");
        std::string request_id = parse_json_string(request_json, "request_id");

        std::string params_str;
        size_t params_start = request_json.find("\"parameters\":");
        if (params_start != std::string::npos) {
            params_start += 12;
            size_t obj_start = request_json.find("{", params_start);
            if (obj_start != std::string::npos) {
                int brace_count = 1;
                size_t pos = obj_start + 1;
                while (pos < request_json.size() && brace_count > 0) {
                    if (request_json[pos] == '{') brace_count++;
                    else if (request_json[pos] == '}') brace_count--;
                    pos++;
                }
                if (brace_count == 0)
                    params_str = request_json.substr(obj_start, pos - obj_start);
            }
        }

        std::string response;

        if (operation == "user_login") {
            std::string username = parse_json_string(params_str, "username");
            std::string password = parse_json_string(params_str, "password");
            response = handle_user_login(fs, username, password);
        } 
        else if (operation == "user_create") {
            std::string admin_user = parse_json_string(params_str, "admin_username");
            std::string admin_pass = parse_json_string(params_str, "admin_password");
            std::string new_user = parse_json_string(params_str, "new_user");
            std::string password = parse_json_string(params_str, "password");
            std::string role_str = parse_json_string(params_str, "role");
            response = handle_user_create(fs, admin_user, admin_pass, new_user, password, role_str, session_id);
        } 
        else if (operation == "user_delete") {
            std::string admin_user = parse_json_string(params_str, "admin_username");
            std::string target_user = parse_json_string(params_str, "target_user");
            response = handle_user_delete(fs, admin_user, target_user, session_id);
        } 
        else if (operation == "user_list") {
            response = handle_user_list(fs, session_id);
        } 
        else if (operation == "file_create") {
            std::string path = parse_json_string(params_str, "path");
            std::string data = parse_json_string(params_str, "data");
            response = handle_file_create(fs, path, data, session_id);
        } 
        else if (operation == "file_read") {
            std::string path = parse_json_string(params_str, "path");
            response = handle_file_read(fs, path, session_id);
        } 
        else if (operation == "file_delete") {
            std::string path = parse_json_string(params_str, "path");
            response = handle_file_delete(fs, path, session_id);
        } 
        else if (operation == "get_stats") {
            response = handle_get_stats(fs, session_id);
        } 
        else if (operation == "file_edit") {
            std::string path = parse_json_string(params_str, "path");
            std::string data = parse_json_string(params_str, "data");
            int index = parse_json_int(params_str, "index");
            response = handle_file_edit(fs, path, data, index, session_id);
        } 
        else if (operation == "file_rename") {
            std::string old_path = parse_json_string(params_str, "old_path");
            std::string new_path = parse_json_string(params_str, "new_path");
            response = handle_file_rename(fs, old_path, new_path, session_id);
        } 
        else if (operation == "file_truncate") {
            std::string path = parse_json_string(params_str, "path");
            response = handle_file_truncate(fs, path, session_id);
        } 
        else if (operation == "dir_create") {
            std::string path = parse_json_string(params_str, "path");
            response = handle_dir_create(fs, path, session_id);
        } 
        else if (operation == "dir_list") {
            std::string path = parse_json_string(params_str, "path");
            response = handle_dir_list(fs, path, session_id);
        } 
        else if (operation == "dir_delete") {
            std::string path = parse_json_string(params_str, "path");
            response = handle_dir_delete(fs, path, session_id);
        } 
        else if (operation == "get_metadata") {
            std::string path = parse_json_string(params_str, "path");
            response = handle_get_metadata(fs, path, session_id);
        } 
        else {
            response = create_error_response("unknown_operation", request_id, -11, "Unknown operation: " + operation);
        }

        return response;

    } catch (const std::exception& e) {
        return create_error_response("parse_error", "unknown", -3, "Failed to parse request: " + std::string(e.what()));
    }
}

std::string handle_user_login(OFSInstance& fs, const std::string& username, const std::string& password) {
    std::string session_id;
    if (user_login(fs, username, password, session_id)) {
        return create_success_response("user_login", "login_req", {{"session_id", session_id}});
    } 
    return create_error_response("user_login", "login_req", -9, "Login failed");
}

std::string handle_user_create(OFSInstance& fs, const std::string& admin_user, const std::string& admin_pass, 
                               const std::string& new_user, const std::string& password, const std::string& role_str, 
                               const std::string& session_id) {
    if (!validate_session(fs, session_id, UserRole::ADMIN))
        return create_error_response("user_create", "create_req", -2, "Permission denied");

    UserRole role = (role_str == "admin") ? UserRole::ADMIN : UserRole::NORMAL;
    if (user_create(fs, admin_user, admin_pass, new_user, password, role))
        return create_success_response("user_create", "create_req", {});
    
    return create_error_response("user_create", "create_req", -2, "User creation failed");
}

std::string handle_user_delete(OFSInstance& fs, const std::string& admin_user, const std::string& target_user, const std::string& session_id) {
    if (!validate_session(fs, session_id, UserRole::ADMIN))
        return create_error_response("user_delete", "delete_req", -2, "Permission denied");

    if (user_delete(fs, admin_user, target_user))
        return create_success_response("user_delete", "delete_req", {});
    
    return create_error_response("user_delete", "delete_req", -2, "User deletion failed");
}

std::string handle_user_list(OFSInstance& fs, const std::string& session_id) {
    if (!validate_session(fs, session_id, UserRole::ADMIN))
        return create_error_response("user_list", "list_req", -2, "Permission denied");

    std::vector<UserInfo> users;
    if (user_list(fs, users)) {
        std::string users_json = "[";
        for (size_t i = 0; i < users.size(); ++i) {
            users_json += user_info_to_json(users[i]);
            if (i < users.size() - 1) users_json += ",";
        }
        users_json += "]";
        return create_success_response("user_list", "list_req", {{"users", users_json}});
    }
    return create_error_response("user_list", "list_req", -1, "Failed to list users");
}

std::string handle_file_create(OFSInstance& fs, const std::string& path, const std::string& data, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("file_create", "create_req", -9, "Invalid session");

    std::string owner = get_username_from_session(fs, session_id);
    std::vector<char> data_vec(data.begin(), data.end());
    if (create_file(fs, path, owner, data_vec.size(), data_vec))
        return create_success_response("file_create", "create_req", {});
    
    return create_error_response("file_create", "create_req", -5, "File creation failed");
}

std::string handle_file_read(OFSInstance& fs, const std::string& path, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("file_read", "read_req", -9, "Invalid session");

    std::vector<char> data;
    if (read_file(fs, path, data)) {
        std::string content(data.begin(), data.end());
        return create_success_response("file_read", "read_req", {{"data", content}});
    }
    return create_error_response("file_read", "read_req", -1, "File read failed");
}

std::string handle_file_delete(OFSInstance& fs, const std::string& path, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("file_delete", "delete_req", -9, "Invalid session");

    if (delete_file(fs, path))
        return create_success_response("file_delete", "delete_req", {});
    
    return create_error_response("file_delete", "delete_req", -1, "File deletion failed");
}

std::string handle_file_edit(OFSInstance& fs, const std::string& path, const std::string& data, int index, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("file_edit", "edit_req", -9, "Invalid session");

    if (file_edit(fs, path, data, static_cast<size_t>(index)))
        return create_success_response("file_edit", "edit_req", {});
    
    return create_error_response("file_edit", "edit_req", -1, "File edit failed");
}

std::string handle_file_rename(OFSInstance& fs, const std::string& old_path, const std::string& new_path, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("file_rename", "rename_req", -9, "Invalid session");

    if (file_rename(fs, old_path, new_path))
        return create_success_response("file_rename", "rename_req", {});
    
    return create_error_response("file_rename", "rename_req", -1, "File rename failed");
}

std::string handle_file_truncate(OFSInstance& fs, const std::string& path, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("file_truncate", "truncate_req", -9, "Invalid session");

    if (file_truncate(fs, path))
        return create_success_response("file_truncate", "truncate_req", {});
    
    return create_error_response("file_truncate", "truncate_req", -1, "File truncate failed");
}

std::string handle_dir_create(OFSInstance& fs, const std::string& path, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("dir_create", "create_req", -9, "Invalid session");
    //change
    if (!fs.root_dir) {
        fs.root_dir = new DirNode("", nullptr);
        std::cout << "[INIT] Root directory created\n";
    }
    
    if (create_dir(fs, path))
        return create_success_response("dir_create", "create_req", {});
    
    return create_error_response("dir_create", "create_req", -1, "Directory creation failed");
}

std::string handle_dir_list(OFSInstance& fs, const std::string& path, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("dir_list", "list_req", -9, "Invalid session");

    std::vector<std::string> dirs;
    if (list_dir(fs, path, dirs)) { 
        std::string dirs_json = "[";
        for (size_t i = 0; i < dirs.size(); ++i) {
            dirs_json += "\"" + dirs[i] + "\"";
            if (i < dirs.size() - 1) dirs_json += ",";
        }
        dirs_json += "]";
        return create_success_response("dir_list", "list_req", {{"directories", dirs_json}});
    } else {
        return create_error_response("dir_list", "list_req", -1, "Directory listing failed");
    }
}

std::string handle_dir_delete(OFSInstance& fs, const std::string& path, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("dir_delete", "delete_req", -9, "Invalid session");

    if (delete_dir(fs, path))
        return create_success_response("dir_delete", "delete_req", {});
    
    return create_error_response("dir_delete", "delete_req", -1, "Directory deletion failed");
}

std::string handle_get_stats(OFSInstance& fs, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("get_stats", "stats_req", -9, "Invalid session");

    FSStats stats;
    if (get_stats(fs, stats)) {
        return create_success_response("get_stats", "stats_req", {
            {"total_size", std::to_string(stats.total_size)},
            {"used_space", std::to_string(stats.used_space)},
            {"free_space", std::to_string(stats.free_space)},
            {"total_files", std::to_string(stats.total_files)},
            {"total_users", std::to_string(stats.total_users)},
            {"fragmentation", std::to_string(stats.fragmentation)}
        });
    }
    return create_error_response("get_stats", "stats_req", -3, "Failed to get stats");
}

std::string handle_get_metadata(OFSInstance& fs, const std::string& path, const std::string& session_id) {
    if (!validate_session(fs, session_id))
        return create_error_response("get_metadata", "metadata_req", -9, "Invalid session");

    FileMetadata meta;
    if (get_metadata(fs, path, meta)) {
        std::map<std::string, std::string> data;
        data["size"] = std::to_string(meta.actual_size);
        data["blocks_used"] = std::to_string(meta.blocks_used);
        return create_success_response("get_metadata", "metadata_req", data);
    }
    return create_error_response("get_metadata", "metadata_req", -1, "Metadata retrieval failed");
}
