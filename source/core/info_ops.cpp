#include "info_ops.h"
#include <iostream>

bool get_stats(OFSInstance& fs, FSStats& stats) {
    stats.total_size = fs.config.total_size;
    
    uint64_t used_blocks = 0;
    for (bool used : fs.free_blocks_bitmap) {
        if (used) used_blocks++;
    }
    stats.used_space = used_blocks * fs.config.block_size;
    stats.free_space = stats.total_size - stats.used_space;
    
    stats.total_files = fs.path_to_inode.size();
    stats.total_directories = 0; 
    stats.total_users = fs.users_map.size();
    stats.active_sessions = fs.active_sessions.size();
    
    if (used_blocks > 0) {
        size_t free_regions = 0;
        bool in_free_region = false;
        for (bool used : fs.free_blocks_bitmap) {
            if (!used && !in_free_region) {
                free_regions++;
                in_free_region = true;
            } else if (used) {
                in_free_region = false;
            }
        }
        stats.fragmentation = (free_regions / (double)used_blocks) * 100.0;
    } else {
        stats.fragmentation = 0.0;
    }
    
    return true;
}

const char* get_error_message(int error_code) {
    switch (error_code) {
        case 0: return "Success";
        case -1: return "Not found";
        case -2: return "Permission denied";
        case -3: return "I/O error";
        case -4: return "Invalid path";
        case -5: return "File exists";
        case -6: return "No space";
        case -7: return "Invalid config";
        case -8: return "Not implemented";
        case -9: return "Invalid session";
        case -10: return "Directory not empty";
        case -11: return "Invalid operation";
        default: return "Unknown error";
    }
}