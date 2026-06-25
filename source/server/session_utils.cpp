#include "session_utils.h"
#include <chrono>

bool validate_session(OFSInstance& fs, const std::string& session_id, UserRole required_role) {
    auto it = fs.active_sessions.find(session_id);
   if (it == fs.active_sessions.end()) {
        return false;
    }
    
    uint64_t current_time = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    
    if (current_time - it->second.last_activity > 1800) { // 30 minutes
        fs.active_sessions.erase(it);
        return false;
    }
    
    it->second.last_activity = current_time;
    
    if (required_role == UserRole::ADMIN && it->second.user.role != UserRole::ADMIN) {
        return false;
    }
    
    return true;
}

std::string get_username_from_session(OFSInstance& fs, const std::string& session_id) {
    auto it = fs.active_sessions.find(session_id);
    if (it == fs.active_sessions.end()) {
        return "";
    }
    return it->second.user.username;
}