
#include "user_ops.h"
#include "ofs_instance.h"
#include <iostream>
#include <cassert>

int main() {
    OFSInstance fs;

    // Initialize admin user
    UserInfo admin;
    std::strncpy(admin.username, "admin", sizeof(admin.username)-1);
    admin.username[sizeof(admin.username)-1] = '\0';
    std::strncpy(admin.password_hash, hash_password("admin123").c_str(), sizeof(admin.password_hash)-1);
    admin.password_hash[sizeof(admin.password_hash)-1] = '\0';
    admin.role = UserRole::ADMIN;
    admin.created_time = 0;
    admin.last_login = 0;
    admin.is_active = 1;
    fs.users_map["admin"] = admin;

    // Test 1: Create a new user
    bool user_created = user_create(fs, "admin", "admin123", "john", "johnpass", UserRole::NORMAL);
    assert(user_created);
    std::cout << "[PASS] User created successfully\n";

    // Test 2: User list
    std::vector<UserInfo> users;
    bool listed = user_list(fs, users);
    assert(listed);
    assert(users.size() == 2); // admin + john
    std::cout << "[PASS] User list retrieved, count: " << users.size() << std::endl;

    // Test 3: Login
    std::string session_id;
    bool logged_in = user_login(fs, "john", "johnpass", session_id);
    assert(logged_in);
    assert(!session_id.empty());
    std::cout << "[PASS] User login successful, session: " << session_id << std::endl;

    // Test 4: Get session info
    auto session_it = fs.active_sessions.find(session_id);
    assert(session_it != fs.active_sessions.end());
    std::cout << "[PASS] Session created and stored\n";

    // Test 5: Failed login (wrong password)
    std::string bad_session;
    bool failed_login = user_login(fs, "john", "wrongpass", bad_session);
    assert(!failed_login);
    std::cout << "[PASS] Failed login with wrong password\n";

    // Test 6: Delete user
    bool user_deleted = user_delete(fs, "admin", "john");
    assert(user_deleted);
    std::cout << "[PASS] User deleted successfully\n";

    // Test 7: Verify user deletion
    bool deleted_login = user_login(fs, "john", "johnpass", session_id);
    assert(!deleted_login);
    std::cout << "[PASS] Deleted user cannot login\n";

    // Test 8: User list after deletion
    users.clear();
    listed = user_list(fs, users);
    assert(listed);
    assert(users.size() == 1); // only admin remains
    std::cout << "[PASS] User list updated after deletion, count: " << users.size() << std::endl;

    return 0;
}