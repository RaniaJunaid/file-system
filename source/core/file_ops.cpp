
#include "file_ops.h"
#include "ofs_instance.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <algorithm>

class OFSEncryption {
private:
    static const unsigned char SUBSTITUTION_TABLE[256];
    static const unsigned char REVERSE_SUBSTITUTION_TABLE[256];
    static const unsigned char XOR_KEY = 0xA7;
    
    static unsigned char rotateLeft(unsigned char byte, int shift) {
        return (byte << shift) | (byte >> (8 - shift));
    }
    
    static unsigned char rotateRight(unsigned char byte, int shift) {
        return (byte >> shift) | (byte << (8 - shift));
    }

public:
    static std::vector<char> encode(const std::vector<char>& data) {
        std::vector<char> encrypted;
        encrypted.reserve(data.size());
        for (size_t i = 0; i < data.size(); ++i) {
            unsigned char byte = static_cast<unsigned char>(data[i]);
            byte ^= XOR_KEY;
            byte = rotateLeft(byte, (i % 5) + 1);
            byte = SUBSTITUTION_TABLE[byte];
            byte ^= (i % 256);
            encrypted.push_back(static_cast<char>(byte));
        }
        return encrypted;
    }
    
    static std::vector<char> decode(const std::vector<char>& data) {
        std::vector<char> decrypted;
        decrypted.reserve(data.size());
        for (size_t i = 0; i < data.size(); ++i) {
            unsigned char byte = static_cast<unsigned char>(data[i]);
            byte ^= (i % 256);
            byte = REVERSE_SUBSTITUTION_TABLE[byte];
            byte = rotateRight(byte, (i % 5) + 1);
            byte ^= XOR_KEY;
            decrypted.push_back(static_cast<char>(byte));
        }
        return decrypted;
    }
};

const unsigned char OFSEncryption::SUBSTITUTION_TABLE[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

const unsigned char OFSEncryption::REVERSE_SUBSTITUTION_TABLE[256] = {
    0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e, 0x81, 0xf3, 0xd7, 0xfb,
    0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87, 0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb,
    0x54, 0x7b, 0x94, 0x32, 0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e,
    0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49, 0x6d, 0x8b, 0xd1, 0x25,
    0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92,
    0x6c, 0x70, 0x48, 0x50, 0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84,
    0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05, 0xb8, 0xb3, 0x45, 0x06,
    0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02, 0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b,
    0x3a, 0x91, 0x11, 0x41, 0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73,
    0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8, 0x1c, 0x75, 0xdf, 0x6e,
    0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89, 0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b,
    0xfc, 0x56, 0x3e, 0x4b, 0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4,
    0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xec, 0x5f,
    0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d, 0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef,
    0xa0, 0xe0, 0x3b, 0x4d, 0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0c, 0x7d
};

static std::vector<uint32_t> allocate_blocks(OFSInstance& fs, uint64_t size) {
    uint32_t blocks_needed = (size + fs.config.block_size - 1) / fs.config.block_size;
    std::vector<uint32_t> allocated;

    uint32_t first_block = 0xFFFFFFFF, count = 0;
    for (size_t i = 0; i < fs.free_blocks_bitmap.size(); ++i) {
        if (!fs.free_blocks_bitmap[i]) {
            if (first_block == 0xFFFFFFFF) first_block = i;
            count++;
            if (count == blocks_needed) break;
        } else {
            first_block = 0xFFFFFFFF;
            count = 0;
        }
    }

    if (count == blocks_needed) {
        for (uint32_t i = first_block; i < first_block + blocks_needed; ++i) {
            fs.free_blocks_bitmap[i] = true;
            allocated.push_back(i);
        }
        return allocated;
    }

    for (size_t i = 0; i < fs.free_blocks_bitmap.size() && allocated.size() < blocks_needed; ++i) {
        if (!fs.free_blocks_bitmap[i]) {
            fs.free_blocks_bitmap[i] = true;
            allocated.push_back(i);
        }
    }

    if (allocated.size() < blocks_needed) {
        for (uint32_t idx : allocated) fs.free_blocks_bitmap[idx] = false;
        allocated.clear();
    }

    return allocated;
}

bool create_file(OFSInstance& fs, const std::string& path,
                 const std::string& owner, uint64_t size,
                 const std::vector<char>& data) {

    if (fs.path_to_inode.find(path) != fs.path_to_inode.end()) {
        std::cerr << "[ERROR] File already exists: " << path << "\n";
        return false;
    }

    std::vector<char> encrypted_data = OFSEncryption::encode(data);

    auto blocks = allocate_blocks(fs, encrypted_data.size());
    if (blocks.empty()) {
        std::cerr << "[ERROR] Not enough space for file: " << path << "\n";
        return false;
    }

    uint32_t inode = fs.inode_table.size();
    fs.inode_table.emplace_back();
    FileEntry& entry = fs.inode_table.back();

    std::strncpy(entry.name, path.c_str(), sizeof(entry.name)-1);
    entry.name[sizeof(entry.name)-1] = '\0';
    entry.size = encrypted_data.size();
    entry.type = static_cast<uint8_t>(EntryType::FILE);
    entry.inode = inode;
    std::strncpy(entry.owner, owner.c_str(), sizeof(entry.owner)-1);
    entry.owner[sizeof(entry.owner)-1] = '\0';

    uint32_t* reserved_blocks = reinterpret_cast<uint32_t*>(entry.reserved);
    reserved_blocks[0] = blocks.size();
    for (size_t i = 0; i < blocks.size() && i+1 < 47; ++i)
        reserved_blocks[i+1] = blocks[i];

    std::fstream omni(fs.omni_filename, std::ios::in | std::ios::out | std::ios::binary);
    if (!omni.is_open()) {
        std::cerr << "[ERROR] Cannot open .omni file\n";
        return false;
    }

    size_t written = 0;
    for (size_t i = 0; i < blocks.size(); ++i) {
        uint64_t offset = fs.config.header_size + blocks[i]*fs.config.block_size;
        omni.seekp(offset);
        uint64_t chunk = std::min(encrypted_data.size() - written, fs.config.block_size);
        omni.write(encrypted_data.data() + written, chunk);
        written += chunk;
    }
    omni.close();

    fs.path_to_inode[path] = inode;
    return true;
}

bool read_file(OFSInstance& fs, const std::string& path, std::vector<char>& out_data) {
    auto it = fs.path_to_inode.find(path);
    if (it == fs.path_to_inode.end()) return false;

    FileEntry& entry = fs.inode_table[it->second];
    uint32_t* reserved_blocks = reinterpret_cast<uint32_t*>(entry.reserved);
    uint32_t num_blocks = reserved_blocks[0];

    std::vector<char> encrypted_data;
    encrypted_data.resize(entry.size);

    std::ifstream omni(fs.omni_filename, std::ios::binary);
    if (!omni.is_open()) return false;

    size_t read_bytes = 0;
    for (uint32_t i = 0; i < num_blocks; ++i) {
        uint64_t offset = fs.config.header_size + reserved_blocks[i+1]*fs.config.block_size;
        omni.seekg(offset);
        uint64_t chunk = std::min(entry.size - read_bytes, fs.config.block_size);
        omni.read(encrypted_data.data() + read_bytes, chunk);
        read_bytes += chunk;
    }

    omni.close();

    out_data = OFSEncryption::decode(encrypted_data);

    return true;
}

bool delete_file(OFSInstance& fs, const std::string& path) {
    auto it = fs.path_to_inode.find(path);
    if (it == fs.path_to_inode.end()) return false;

    FileEntry& entry = fs.inode_table[it->second];
    uint32_t* reserved_blocks = reinterpret_cast<uint32_t*>(entry.reserved);
    uint32_t num_blocks = reserved_blocks[0];

    for (uint32_t i = 0; i < num_blocks; ++i)
        fs.free_blocks_bitmap[reserved_blocks[i+1]] = false;

    fs.path_to_inode.erase(path);
    std::memset(&entry, 0, sizeof(entry));

    return true;
}

bool file_exists(OFSInstance& fs, const std::string& path) {
    return fs.path_to_inode.find(path) != fs.path_to_inode.end();
}

bool file_edit(OFSInstance& fs, const std::string& path, const std::string& data, size_t index) {
    auto it = fs.path_to_inode.find(path);
    if (it == fs.path_to_inode.end()) return false;

    std::vector<char> existing_data;
    if (!read_file(fs, path, existing_data)) {
        existing_data.clear();
    }

    if (index + data.size() > existing_data.size()) {
        existing_data.resize(index + data.size(), '\0');
    }

    for (size_t i = 0; i < data.size(); ++i) {
        existing_data[index + i] = data[i];
    }

    std::vector<char> encrypted_data = OFSEncryption::encode(existing_data);

    FileEntry& entry = fs.inode_table[it->second];
    uint32_t* reserved_blocks = reinterpret_cast<uint32_t*>(entry.reserved);
    uint32_t num_blocks = reserved_blocks[0];

    std::fstream omni(fs.omni_filename, std::ios::in | std::ios::out | std::ios::binary);
    if (!omni.is_open()) return false;

    size_t written = 0;
    for (uint32_t i = 0; i < num_blocks && written < encrypted_data.size(); ++i) {
        uint64_t offset = fs.config.header_size + reserved_blocks[i+1]*fs.config.block_size;
        omni.seekp(offset);
        uint64_t chunk = std::min(encrypted_data.size() - written, fs.config.block_size);
        omni.write(encrypted_data.data() + written, chunk);
        written += chunk;
    }

    entry.size = encrypted_data.size();
    omni.close();
    return true;
}

bool file_truncate(OFSInstance& fs, const std::string& path) {
    auto it = fs.path_to_inode.find(path);
    if (it == fs.path_to_inode.end()) return false;

    FileEntry& entry = fs.inode_table[it->second];
    uint32_t* reserved_blocks = reinterpret_cast<uint32_t*>(entry.reserved);
    uint32_t num_blocks = reserved_blocks[0];

    const std::string pattern = "siruamr";

    std::fstream omni(fs.omni_filename, std::ios::in | std::ios::out | std::ios::binary);
    if (!omni.is_open()) return false;

    size_t written = 0;
    for (uint32_t i = 0; i < num_blocks && written < entry.size; ++i) {
        uint64_t offset = fs.config.header_size + reserved_blocks[i+1]*fs.config.block_size;
        omni.seekp(offset);
        for (size_t j = 0; j < fs.config.block_size && written < entry.size; j += pattern.size()) {
            size_t chunk = std::min(pattern.size(), entry.size - written);
            omni.write(pattern.data(), chunk);
            written += chunk;
        }
    }

    entry.size = 0;
    omni.close();
    return true;
}

bool file_rename(OFSInstance& fs, const std::string& old_path, const std::string& new_path) {
    auto it = fs.path_to_inode.find(old_path);
    if (it == fs.path_to_inode.end()) return false;

    if (fs.path_to_inode.find(new_path) != fs.path_to_inode.end()) return false;

    uint32_t inode = it->second;
    fs.path_to_inode.erase(it);
    fs.path_to_inode[new_path] = inode;

    FileEntry& entry = fs.inode_table[inode];
    std::strncpy(entry.name, new_path.c_str(), sizeof(entry.name)-1);
    entry.name[sizeof(entry.name)-1] = '\0';

    return true;
}

bool set_permissions(OFSInstance& fs, const std::string& path, uint32_t permissions) {
    auto it = fs.path_to_inode.find(path);
    if (it == fs.path_to_inode.end()) return false;

    fs.inode_table[it->second].permissions = permissions;
    return true;
}

bool get_metadata(OFSInstance& fs, const std::string& path, FileMetadata& meta) {
    auto it = fs.path_to_inode.find(path);
    if (it == fs.path_to_inode.end()) return false;

    FileEntry& entry = fs.inode_table[it->second];
    meta = FileMetadata(path, entry);

    uint32_t* reserved_blocks = reinterpret_cast<uint32_t*>(entry.reserved);
    meta.blocks_used = reserved_blocks[0];
    meta.actual_size = entry.size;

    return true;
}