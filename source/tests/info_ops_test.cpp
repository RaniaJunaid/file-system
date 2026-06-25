#include "info_ops.h"
#include "file_ops.h"
#include "dir_ops.h"
#include "user_ops.h"
#include "ofs_instance.h"
#include <iostream>
#include <vector>
#include <cassert>
#include <fstream>

int main() {
    OFSInstance fs;
    fs.config.header_size = 512;
    fs.config.block_size = 16;
    fs.config.total_size = 1024;
    fs.free_blocks_bitmap.resize(fs.config.total_size / fs.config.block_size, false);
    fs.omni_filename = "test.omni";
    fs.root_dir = new DirNode("/");

    // Create test omni file
    std::ofstream out(fs.omni_filename, std::ios::binary | std::ios::trunc);
    out.seekp(fs.config.total_size - 1);
    out.write("", 1);
    out.close();

    // Add some test data
    create_dir(fs, "/test_dir");
    std::vector<char> data(32, 'X');
    create_file(fs, "/test_file.txt", "test_user", data.size(), data);

    // Add test user
    UserInfo user;
    std::strncpy(user.username, "test_user", sizeof(user.username)-1);
    std::strncpy(user.password_hash, "hash", sizeof(user.password_hash)-1);
    user.role = UserRole::NORMAL;
    user.is_active = 1;
    fs.users_map["test_user"] = user;

    // Add test session
    SessionInfo session;
    std::strncpy(session.session_id, "test_session", sizeof(session.session_id)-1);
    session.user = user;
    fs.active_sessions["test_session"] = session;

    // Test 1: Get file system stats
    FSStats stats;
    bool got_stats = get_stats(fs, stats);
    assert(got_stats);
    std::cout << "[PASS] Got file system stats\n";
    std::cout << "Total size: " << stats.total_size << std::endl;
    std::cout << "Used space: " << stats.used_space << std::endl;
    std::cout << "Free space: " << stats.free_space << std::endl;
    std::cout << "Fragmentation: " << stats.fragmentation << "%" << std::endl;

    // Test 2: Error messages
    const char* error_msg = get_error_message(0);
    assert(std::string(error_msg) == "Success");
    std::cout << "[PASS] Success error message: " << error_msg << std::endl;

    error_msg = get_error_message(-1);
    assert(std::string(error_msg) == "Not found");
    std::cout << "[PASS] Not found error message: " << error_msg << std::endl;

    error_msg = get_error_message(-2);
    assert(std::string(error_msg) == "Permission denied");
    std::cout << "[PASS] Permission denied error message: " << error_msg << std::endl;

    error_msg = get_error_message(-999);
    assert(std::string(error_msg) == "Unknown error");
    std::cout << "[PASS] Unknown error message: " << error_msg << std::endl;

    // Test 3: Get metadata
    FileMetadata meta;
    bool got_meta = get_metadata(fs, "/test_file.txt", meta);
    assert(got_meta);
    std::cout << "[PASS] Got file metadata\n";
    std::cout << "File path: " << meta.path << std::endl;
    std::cout << "File size: " << meta.entry.size << std::endl;
    std::cout << "Blocks used: " << meta.blocks_used << std::endl;
    std::cout << "Actual size: " << meta.actual_size << std::endl;

    // Cleanup
    delete_file(fs, "/test_file.txt");
    delete_dir(fs, "/test_dir");
    delete fs.root_dir;

    return 0;
}