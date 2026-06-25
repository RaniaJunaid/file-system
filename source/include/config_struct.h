#ifndef CONFIG_STRUCT_H
#define CONFIG_STRUCT_H

#include <cstdint>

struct Config {
    uint64_t total_size = 0;           // Total file system size in bytes
    uint64_t header_size = 0;          // Header size (OMNIHeader)
    uint64_t block_size = 0;           // Block size in bytes
    uint32_t max_filename_length = 255;
    uint32_t max_files = 0;            // Maximum number of files
    uint32_t max_users = 0;            // Maximum number of users

    Config() = default;
};

#endif
