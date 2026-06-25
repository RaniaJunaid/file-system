
#include "fs_init.h"
#include "config.h"
#include "fs_load.h"
#include "user_ops.h"  
#include <iostream>
#include <cstring>

bool fs_init(OFSInstance& fs, const std::string& uconf_file, const std::string& omni_file) {
    fs.omni_filename = omni_file;

    ConfigParser parser;
    if (!parser.load(uconf_file)) {
        std::cerr << "[ERROR] " << parser.getLastError() << "\n";
        return false;
    }
    fs.config = parser.getConfig();

    if (!fs_load(fs)) {
        std::cerr << "[ERROR] Failed to load .omni file\n";
        return false;
    }

    if (fs.users_map.find("admin") == fs.users_map.end()) {
        std::cout << "[INIT] Creating admin user in memory...\n";
        
        UserInfo admin;
        std::strncpy(admin.username, "admin", sizeof(admin.username)-1);
        admin.username[sizeof(admin.username)-1] = '\0';
        
        std::string hashed_password = hash_password("admin123");
        std::strncpy(admin.password_hash, hashed_password.c_str(), sizeof(admin.password_hash)-1);
        admin.password_hash[sizeof(admin.password_hash)-1] = '\0';
        
        admin.role = UserRole::ADMIN;
        admin.created_time = time(nullptr);
        admin.last_login = 0;
        admin.is_active = 1;
        
        fs.users_map["admin"] = admin;
        std::cout << "[INIT] Admin user created in memory\n";
    } else {
        std::cout << "[INIT] Admin user already exists\n";
    }

    return true;
}