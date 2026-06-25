#ifndef USER_OPS_H
#define USER_OPS_H

#include "ofs_instance.h"
#include <string>

bool user_create(OFSInstance& fs, const std::string& admin_username, 
                 const std::string& admin_password,
                 const std::string& new_user, 
                 const std::string& password,
                 UserRole role);

bool user_delete(OFSInstance& fs, const std::string& admin_username, 
                 const std::string& target_user);

bool user_login(OFSInstance& fs, const std::string& username, 
                const std::string& password,
                std::string& session_id);

std::string hash_password(const std::string& password);
std::string generate_session_id();

bool user_list(OFSInstance& fs, std::vector<UserInfo>& users);

#endif 
