
#include "fs_format.h"
#include "fs_io.h"
#include "ofs_types.h"
#include "config.h"
#include <vector>
#include <fstream>
#include <iostream>
#include <cstring>

static void writeZeros1(std::ofstream &f, size_t count) {
    const size_t CHUNK = 4096;
    static char zeros[CHUNK];
    memset(zeros, 0, sizeof(zeros));
    while (count > 0) {
        size_t w = std::min(count, CHUNK);
        f.write(zeros, w);
        count -= w;
    }
}

bool fs_format(const std::string &filename, const Config &config, const std::string &student_id) {
    std::ofstream file(filename, std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "[FS_FORMAT] Cannot create file: " << filename << "\n";
        return false;
    }

    OMNIHeader header;
    std::memset(&header, 0, sizeof(header));
    std::memcpy(header.magic, "OMNIFS01", 8);
    header.format_version = 0x00010000;
    header.total_size = config.total_size;
    header.header_size = config.header_size;
    header.block_size = config.block_size;
    std::strncpy(header.student_id, student_id.c_str(), sizeof(header.student_id) - 1);

    header.user_table_offset = header.header_size;
    header.file_state_storage_offset = header.user_table_offset + config.max_users * sizeof(UserInfo);
    header.change_log_offset = header.file_state_storage_offset + config.max_files * sizeof(FileEntry);

    
    size_t data_blocks = 0;
    if (config.block_size + 1 > 0 && header.total_size > header.change_log_offset) {
        data_blocks = (header.total_size - header.change_log_offset) / (config.block_size + 1);
    } else {
        data_blocks = 0;
    }

    writeStruct(file, header);

    UserInfo empty_user;
    std::memset(&empty_user, 0, sizeof(empty_user));
    for (uint32_t i = 0; i < config.max_users; ++i) {
        writeStruct(file, empty_user);
    }

    FileEntry empty_file;
    std::memset(&empty_file, 0, sizeof(empty_file));
    for (uint32_t i = 0; i < config.max_files; ++i) {
        writeStruct(file, empty_file);
    }

    std::vector<char> bitmap(data_blocks, 0); // all free: 0 means free, 1 means used
    file.seekp(header.change_log_offset);
    if (data_blocks > 0) file.write(bitmap.data(), bitmap.size());

    size_t written_bytes = uint64_t(header.change_log_offset) + bitmap.size();
    if (header.total_size > written_bytes) {
        writeZeros1(file, header.total_size - written_bytes);
    }

    file.close();
    std::cout << "[FS_FORMAT] Created omni file '" << filename << "' size=" << header.total_size
              << " data_blocks=" << data_blocks << "\n";
    return true;
}
