#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>     // <-- ADD THIS
#include "../core/fs_format.h"
#include "../core/config.h"
#include "../include/ofs_types.h"


int main() {
    // Ensure the directory exists
    std::filesystem::create_directories("omni_files");

    // 1. Create a Config instance (matches your uconf)
    Config config;
    config.total_size = 104857600;       // 100 MB
    config.header_size = 512;            // Header size
    config.block_size = 4096;            // Block size
    config.max_filename_length = 255;    // Max filename
    config.max_files = 1024;             // Max files
    config.max_users = 100;              // Max users

    std::string student_id = "12345678";

    // 2. Format the filesystem inside the correct folder
    std::string fs_filename = "omni_files/studentid.omni";

    bool success = fs_format(fs_filename, config, student_id);

    if (!success) {
        std::cerr << "[ERROR] fs_format failed.\n";
        return 1;
    }

    std::cout << "[INFO] fs_format succeeded, reading header...\n";

    // 3. Open the file and read the header
    std::ifstream file(fs_filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not open " << fs_filename << "\n";
        return 1;
    }

    OMNIHeader header;
    file.read(reinterpret_cast<char*>(&header), sizeof(OMNIHeader));

    if (!file) {
        std::cerr << "[ERROR] Failed to read header\n";
        return 1;
    }

    // 4. Print key header fields for verification
    std::cout << "Magic: " << std::string(header.magic, 8) << "\n";
    std::cout << "Format version: " << header.format_version << "\n";
    std::cout << "Total size: " << header.total_size << "\n";
    std::cout << "Header size: " << header.header_size << "\n";
    std::cout << "Block size: " << header.block_size << "\n";
    std::cout << "User table offset: " << header.user_table_offset << "\n";
    std::cout << "File table offset: " << header.file_state_storage_offset << "\n";
    std::cout << "Data blocks offset: " << header.change_log_offset << "\n";

    // 5. Quick sanity checks
    if (header.total_size != config.total_size) {
        std::cerr << "[ERROR] total_size mismatch\n";
        return 1;
    }
    if (header.header_size != config.header_size) {
        std::cerr << "[ERROR] header_size mismatch\n";
        return 1;
    }
    if (header.block_size != config.block_size) {
        std::cerr << "[ERROR] block_size mismatch\n";
        return 1;
    }

    std::cout << "[INFO] fs_format test passed successfully.\n";
    return 0;
}
