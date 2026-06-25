#ifndef FS_IO_H
#define FS_IO_H

#include <fstream>
#include "ofs_types.h"

bool writeZeros(std::ofstream &file, size_t size);

template <typename T>
bool writeStruct(std::ofstream &file, const T &s);

#endif
