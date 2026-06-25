#include "user_ops.h"
#include <unordered_map>
#include <chrono>
#include <random>
#include <cstring>
#include <iostream>
#include<algorithm>

using namespace std;


std::string hash_password(const std::string& password) {
    std::string h = password;
    std::reverse(h.begin(), h.end());
    h += std::to_string(password.size());
    return h.substr(0, 64); 
}

std::string generate_session_id() {
    static const char charset[] =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    static std::mt19937 rng{ std::random_device{}() };
    static std::uniform_int_distribution<> dist(0, sizeof(charset) - 2);
    std::string id;
    for (int i = 0; i < 32; ++i)
        id += charset[dist(rng)];
    return id;
}

uint64_t current_time() {
    return chrono::duration_cast<chrono::seconds>(
        chrono::system_clock::now().time_since_epoch()
    ).count();
}


bool user_create(OFSInstance& fs, const std::string& admin_username, 
                 const std::string& admin_password,
                 const std::string& new_user, 
                 const std::string& password,
                 UserRole role)
{
    (void)admin_password;
    auto it_admin = fs.users_map.find(admin_username);
    if (it_admin == fs.users_map.end() || it_admin->second.role != UserRole::ADMIN) {
        cerr << "[ERROR] Only admin can create users\n";
        return false;
    }

    if (fs.users_map.find(new_user) != fs.users_map.end()) {
        cerr << "[ERROR] User already exists\n";
        return false;
    }

    UserInfo info;
    std::strncpy(info.username, new_user.c_str(), sizeof(info.username)-1);
    info.username[sizeof(info.username)-1] = '\0';

    std::string hashed = hash_password(password);
    std::strncpy(info.password_hash, hashed.c_str(), sizeof(info.password_hash)-1);
    info.password_hash[sizeof(info.password_hash)-1] = '\0';

    info.role = role;
    info.created_time = current_time();
    info.last_login = 0;
    info.is_active = 1;

    fs.users_map[new_user] = info;

    cout << "[INFO] User " << new_user << " created successfully\n";
    return true;
}

bool user_delete(OFSInstance& fs, const std::string& admin_username, 
                 const std::string& target_user)
{
    auto it_admin = fs.users_map.find(admin_username);
    if (it_admin == fs.users_map.end() || it_admin->second.role != UserRole::ADMIN) {
        cerr << "[ERROR] Only admin can delete users\n";
        return false;
    }

    auto it = fs.users_map.find(target_user);
    if (it == fs.users_map.end()) {
        cerr << "[ERROR] User not found\n";
        return false;
    }

    it->second.is_active = 0;
    fs.users_map.erase(it);

    cout << "[INFO] User " << target_user << " deleted successfully\n";
    return true;
}

bool user_login(OFSInstance& fs, const std::string& username, 
                const std::string& password,
                std::string& session_id)
{
    std::cout << "[DEBUG] Login attempt - username: '" << username << "', password: '" << password << "'\n";
    std::cout << "[DEBUG] Users in map: " << fs.users_map.size() << "\n";
    
    for (const auto& [name, user] : fs.users_map) {
        std::cout << "[DEBUG] User found: '" << name << "' (active: " << (int)user.is_active 
                  << ", role: " << (user.role == UserRole::ADMIN ? "admin" : "normal") << ")\n";
    }

    if (fs.users_map.empty() && username == "admin" && password == "admin123") {
        std::cout << "[AUTO-CREATE] No users found, creating default admin user...\n";
        
        UserInfo admin;
        std::strncpy(admin.username, "admin", sizeof(admin.username)-1);
        admin.username[sizeof(admin.username)-1] = '\0';

        std::string hashed = hash_password("admin123");
        std::strncpy(admin.password_hash, hashed.c_str(), sizeof(admin.password_hash)-1);
        admin.password_hash[sizeof(admin.password_hash)-1] = '\0';

        admin.role = UserRole::ADMIN;
        admin.created_time = current_time();
        admin.last_login = 0;
        admin.is_active = 1;

        fs.users_map["admin"] = admin;
        
        std::cout << "[AUTO-CREATE] Admin user created successfully\n";
        std::cout << "[AUTO-CREATE] Password hash: " << hashed << "\n";
        
        std::cout << "[AUTO-CREATE] Retrying login...\n";
        return user_login(fs, username, password, session_id);
    }

    auto it = fs.users_map.find(username);
    if (it == fs.users_map.end() || it->second.is_active == 0) {
        std::cerr << "[ERROR] User not found or inactive\n";
        return false;
    }

    std::string input_hash = hash_password(password);
    std::cout << "[DEBUG] Input password hash: " << input_hash << "\n";
    std::cout << "[DEBUG] Stored password hash: " << it->second.password_hash << "\n";

    if (input_hash != it->second.password_hash) {
        std::cerr << "[ERROR] Incorrect password\n";
        return false;
    }

    session_id = generate_session_id();

    SessionInfo sess;
    sess.user = it->second;
    std::strncpy(sess.session_id, session_id.c_str(), sizeof(sess.session_id)-1);
    sess.session_id[sizeof(sess.session_id)-1] = '\0';
    sess.login_time = current_time();
    sess.last_activity = current_time();
    sess.operations_count = 0;

    fs.active_sessions[session_id] = sess;

    std::cout << "[INFO] User " << username << " logged in successfully, session: " << session_id << "\n";
    return true;
}

bool user_list(OFSInstance& fs, std::vector<UserInfo>& users) {
    users.clear();
    for (const auto& [username, user_info] : fs.users_map) {
        users.push_back(user_info);
    }
    return true;
}