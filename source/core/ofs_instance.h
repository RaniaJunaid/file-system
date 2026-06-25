#ifndef OFS_INSTANCE_H
#define OFS_INSTANCE_H

#include <unordered_map>
#include <vector>
#include <string>
#include <cstdint>
#include "ofs_types.h"
#include "config_struct.h"

struct DirNode {
    std::string name;
    DirNode* parent;
    std::unordered_map<std::string, DirNode*> children; // Subdirectories
    std::unordered_map<std::string, uint32_t> files;    
    DirNode(const std::string& n, DirNode* p = nullptr)
        : name(n), parent(p) {}
};

struct OFSInstance {
    Config config;                                   
    std::unordered_map<std::string, UserInfo> users_map; 
    std::vector<FileEntry> inode_table;             
    DirNode* root_dir = nullptr;                  
    std::unordered_map<std::string, uint32_t> path_to_inode; 
    std::vector<bool> free_blocks_bitmap;           
    std::string omni_filename;                      
    std::unordered_map<std::string, SessionInfo> active_sessions;

    OMNIHeader omni_header;
    uint64_t data_region_offset = 0;
};

#endif 



