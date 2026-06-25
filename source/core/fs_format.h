#ifndef FS_FORMAT_H
#define FS_FORMAT_H

#include <string>
#include "config.h"
#include "ofs_types.h"

bool fs_format(const std::string& filename, const Config& config, const std::string& student_id);
static void writeZeros1(std::ofstream &f, size_t count);

#endif 
