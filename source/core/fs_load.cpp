
#include "fs_load.h"
#include "ofs_instance.h"
#include "config_struct.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <cstring>

bool fs_load(OFSInstance &fs) {
    std::ifstream f(fs.omni_filename, std::ios::binary);
    if (!f.is_open()) {
        std::cerr << "[FS_LOAD] cannot open omni file: " << fs.omni_filename << "\n";
        return false;
    }

    OMNIHeader header;
    f.read(reinterpret_cast<char*>(&header), sizeof(OMNIHeader));
    if (!f) {
        std::cerr << "[FS_LOAD] cannot read header\n";
        return false;
    }
    fs.omni_header = header;

    size_t data_blocks = 0;
    if (fs.config.block_size + 1 > 0 && header.total_size > header.change_log_offset) {
        data_blocks = (header.total_size - header.change_log_offset) / (fs.config.block_size + 1);
    }

    std::vector<char> bitmap_bytes(data_blocks);
    if (data_blocks > 0) {
        f.seekg(header.change_log_offset, std::ios::beg);
        f.read(bitmap_bytes.data(), data_blocks);
        if (!f) {
            std::cerr << "[FS_LOAD] failed to read bitmap\n";
            return false;
        }
    }

    fs.free_blocks_bitmap.clear();
    fs.free_blocks_bitmap.resize(data_blocks);
    for (size_t i = 0; i < data_blocks; ++i) {
        fs.free_blocks_bitmap[i] = (bitmap_bytes[i] != 0);
    }

    fs.data_region_offset = header.change_log_offset + data_blocks;

    fs.inode_table.clear();
    fs.inode_table.resize(fs.config.max_files);
    f.seekg(header.file_state_storage_offset, std::ios::beg);
    for (uint32_t i = 0; i < fs.config.max_files; ++i) {
        FileEntry fe;
        f.read(reinterpret_cast<char*>(&fe), sizeof(FileEntry));
        if (!f) {
            std::cerr << "[FS_LOAD] failed to read inode entry " << i << "\n";
            return false;
        }
        fs.inode_table[i] = fe;
        if (fe.name[0] != '\0') {
            std::string path(fe.name);
            fs.path_to_inode[path] = i;
        }
    }

    f.close();
    std::cout << "[FS_LOAD] Loaded OMNI: data_blocks=" << data_blocks
              << " data_region_offset=" << fs.data_region_offset << "\n";
    return true;
}
