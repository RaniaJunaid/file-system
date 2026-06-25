#include "fs_init.h"
#include "user_ops.h"
#include "file_ops.h"
#include "dir_ops.h"
#include "fs_io.h"
#include <iostream>
#include <fstream>
#include <cstring>

bool save_users_to_omni(OFSInstance& fs, const std::string& omni_path) {
    std::fstream file(omni_path, std::ios::in | std::ios::out | std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Cannot open .omni file for writing\n";
        return false;
    }

    // Read header to find user table offset
    OMNIHeader header;
    file.read(reinterpret_cast<char*>(&header), sizeof(header));
    
    if (std::string(header.magic, 8) != "OMNIFS01") {
        std::cerr << "Invalid .omni file\n";
        return false;
    }

    // Seek to user table
    file.seekp(header.user_table_offset);

    // Write users to the user table
    UserInfo empty_user;
    memset(&empty_user, 0, sizeof(UserInfo));

    for (uint32_t i = 0; i < fs.config.max_users; ++i) {
        if (i < fs.users_map.size()) {
            // This is simplified - you'd need to map index to actual user
            // For now, we'll just write the admin user at position 0
            if (i == 0) {
                auto it = fs.users_map.find("admin");
                if (it != fs.users_map.end()) {
                    file.write(reinterpret_cast<const char*>(&it->second), sizeof(UserInfo));
                } else {
                    file.write(reinterpret_cast<const char*>(&empty_user), sizeof(UserInfo));
                }
            } else {
                file.write(reinterpret_cast<const char*>(&empty_user), sizeof(UserInfo));
            }
        } else {
            file.write(reinterpret_cast<const char*>(&empty_user), sizeof(UserInfo));
        }
    }

    file.close();
    return true;
}

int main() {
    OFSInstance fs;
    
    // Initialize with your files
    if (!fs_init(fs, "configs/studentid.uconf", "omni_files/studentid.omni")) {
        std::cout << "Failed to initialize file system\n";
        return 1;
    }
    
    std::cout << "=== Initializing File System ===\n";
    
    // 1. Create admin user in memory
    std::cout << "1. Creating admin user...\n";
    
    UserInfo admin;
    strncpy(admin.username, "admin", sizeof(admin.username)-1);
    admin.username[sizeof(admin.username)-1] = '\0';
    
    // Create password hash
    std::string hashed_password = hash_password("admin123");
    strncpy(admin.password_hash, hashed_password.c_str(), sizeof(admin.password_hash)-1);
    admin.password_hash[sizeof(admin.password_hash)-1] = '\0';
    
    admin.role = UserRole::ADMIN;
    admin.created_time = time(nullptr);
    admin.last_login = 0;
    admin.is_active = 1;
    
    fs.users_map["admin"] = admin;
    std::cout << "   Created admin user in memory\n";

    // 2. Save users to .omni file
    std::cout << "2. Saving users to .omni file...\n";
    if (save_users_to_omni(fs, "omni_files/studentid.omni")) {
        std::cout << "   ✓ Users saved to .omni file\n";
    } else {
        std::cout << "   ✗ Failed to save users to .omni file\n";
    }

    // 3. Test by reloading the file system
    std::cout << "3. Testing reload...\n";
    OFSInstance fs_test;
    if (fs_init(fs_test, "configs/studentid.uconf", "omni_files/studentid.omni")) {
        if (fs_test.users_map.find("admin") != fs_test.users_map.end()) {
            std::cout << "   ✓ Admin user found after reload!\n";
            
            // Test login
            std::string session_id;
            if (user_login(fs_test, "admin", "admin123", session_id)) {
                std::cout << "   ✓ Login successful! Session: " << session_id << std::endl;
            } else {
                std::cout << "   ✗ Login failed after reload\n";
            }
        } else {
            std::cout << "   ✗ Admin user NOT found after reload\n";
        }
    } else {
        std::cout << "   ✗ Failed to reload file system\n";
    }
    
    std::cout << "\n=== File System Initialization Complete ===\n";
    
    return 0;
}