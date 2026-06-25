#include "fs_io.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>

bool writeZeros(std::ofstream &file, size_t size) {
    std::vector<char> zeros(size, 0);
    file.write(zeros.data(), size);
    return file.good();
}

template <typename T>
bool writeStruct(std::ofstream &file, const T &s) {
    file.write(reinterpret_cast<const char*>(&s), sizeof(T));
    return file.good();
}

template bool writeStruct<OMNIHeader>(std::ofstream&, const OMNIHeader&);
template bool writeStruct<UserInfo>(std::ofstream&, const UserInfo&);
template bool writeStruct<FileEntry>(std::ofstream&, const FileEntry&);
