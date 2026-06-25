

#include "dir_ops.h"
#include "ofs_instance.h"
#include <cassert>
#include <iostream>

int main() {
    OFSInstance fs;
    fs.root_dir = new DirNode("/", nullptr);

    // Test 1: Create directories
    bool created = create_dir(fs, "/dir1");
    assert(created);
    std::cout << "[PASS] Directory created successfully\n";

    // Test 2: Create nested directory
    created = create_dir(fs, "/dir1/subdir");
    assert(created);
    std::cout << "[PASS] Nested directory created successfully\n";

    // Test 3: Directory exists
    bool exists = dir_exists(fs, "/dir1");
    assert(exists);
    std::cout << "[PASS] Directory exists check\n";

    bool nested_exists = dir_exists(fs, "/dir1/subdir");
    assert(nested_exists);
    std::cout << "[PASS] Nested directory exists check\n";

    // Test 4: Non-existent directory
    bool not_exists = dir_exists(fs, "/nonexistent");
    assert(!not_exists);
    std::cout << "[PASS] Non-existent directory correctly reported\n";

    // Test 5: List directory
    std::cout << "[INFO] Listing /dir1:\n";
    std::vector<std::string> entries;
    if (list_dir(fs, "/dir1", entries)) {
        std::cout << "[INFO] Listing /dir1:\n";
        for (auto& e : entries) {
            std::cout << e << "\n";
        }
    } else {
        std::cout << "[ERROR] Failed to list /dir1\n";
    }

    // Test 6: Delete nested directory
    bool deleted = delete_dir(fs, "/dir1/subdir");
    assert(deleted);
    std::cout << "[PASS] Nested directory deleted successfully\n";

    // Test 7: Try deleting again (should fail)
    bool deleted_fail = delete_dir(fs, "/dir1/subdir");
    assert(!deleted_fail);
    std::cout << "[PASS] Deleting non-existent directory correctly failed\n";

    // Test 8: Verify deletion
    bool still_exists = dir_exists(fs, "/dir1/subdir");
    assert(!still_exists);
    std::cout << "[PASS] Deleted directory no longer exists\n";

    // Clean up root
    deleted = delete_dir(fs, "/dir1");
    assert(deleted);
    std::cout << "[PASS] Root child directory deleted successfully\n";

    delete fs.root_dir;
    return 0;
}
