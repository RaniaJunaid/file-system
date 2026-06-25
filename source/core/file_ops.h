

#ifndef FILE_OPS_H
#define FILE_OPS_H

#include "ofs_instance.h"
#include "ofs_types.h"
#include <vector>
#include <string>

bool create_file(OFSInstance& fs, const std::string& path,
                 const std::string& owner, uint64_t size,
                 const std::vector<char>& data);

bool read_file(OFSInstance& fs, const std::string& path,
               std::vector<char>& out_data);

bool delete_file(OFSInstance& fs, const std::string& path);


bool file_edit(OFSInstance& fs, const std::string& path, const std::string& data, size_t index);
bool file_truncate(OFSInstance& fs, const std::string& path);
bool file_rename(OFSInstance& fs, const std::string& old_path, const std::string& new_path);
bool file_exists(OFSInstance& fs, const std::string& path);
bool set_permissions(OFSInstance& fs, const std::string& path, uint32_t permissions);
bool get_metadata(OFSInstance& fs, const std::string& path, FileMetadata& meta);


#endif 
