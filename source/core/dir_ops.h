
#ifndef DIR_OPS_H
#define DIR_OPS_H

#include "ofs_instance.h"
#include <string>
#include <vector>



DirNode* get_dir_node(OFSInstance& fs, const std::string& path);

bool create_dir(OFSInstance& fs, const std::string& path);
bool delete_dir(OFSInstance& fs, const std::string& path);
bool list_dir(OFSInstance& fs, const std::string& path, std::vector<std::string>& entries);

bool dir_exists(OFSInstance& fs, const std::string& path);

#endif 

