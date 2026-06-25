#ifndef SESSION_UTILS_H
#define SESSION_UTILS_H

#include "ofs_instance.h"
#include "ofs_types.h"  
#include <string>

bool validate_session(OFSInstance& fs, const std::string& session_id, UserRole required_role = UserRole::NORMAL);
std::string get_username_from_session(OFSInstance& fs, const std::string& session_id);

#endif