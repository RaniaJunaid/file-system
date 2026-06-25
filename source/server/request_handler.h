

#ifndef REQUEST_HANDLER_H
#define REQUEST_HANDLER_H

#include "ofs_types.h"
#include "user_ops.h"
#include "file_ops.h"
#include "dir_ops.h"
#include "info_ops.h"
#include <string>
#include <vector>
#include <map>

std::string handle_request(OFSInstance& fs, const std::string& request_json);

std::string handle_user_login(OFSInstance& fs, const std::string& username, const std::string& password);
std::string handle_user_create(OFSInstance& fs, const std::string& admin_user, const std::string& admin_pass,
                               const std::string& new_user, const std::string& password, const std::string& role_str,
                               const std::string& session_id);
std::string handle_user_delete(OFSInstance& fs, const std::string& admin_user, const std::string& target_user,
                               const std::string& session_id);
std::string handle_user_list(OFSInstance& fs, const std::string& session_id);

std::string handle_file_create(OFSInstance& fs, const std::string& path, const std::string& data, const std::string& session_id);
std::string handle_file_read(OFSInstance& fs, const std::string& path, const std::string& session_id);
std::string handle_file_delete(OFSInstance& fs, const std::string& path, const std::string& session_id);
std::string handle_file_edit(OFSInstance& fs, const std::string& path, const std::string& data, int index, const std::string& session_id);
std::string handle_file_rename(OFSInstance& fs, const std::string& old_path, const std::string& new_path, const std::string& session_id);
std::string handle_file_truncate(OFSInstance& fs, const std::string& path, const std::string& session_id);

std::string handle_dir_create(OFSInstance& fs, const std::string& path, const std::string& session_id);
std::string handle_dir_list(OFSInstance& fs, const std::string& path, const std::string& session_id);
std::string handle_dir_delete(OFSInstance& fs, const std::string& path, const std::string& session_id);

std::string handle_get_stats(OFSInstance& fs, const std::string& session_id);
std::string handle_get_metadata(OFSInstance& fs, const std::string& path, const std::string& session_id);

#endif 
