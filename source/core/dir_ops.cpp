
#include "dir_ops.h"
#include "ofs_instance.h"
#include <iostream>

static std::string trim_trailing_slash(const std::string& path) {
    if (path.size() > 1 && path.back() == '/') return path.substr(0, path.size() - 1);
    return path;
}

DirNode* get_dir_node(OFSInstance& fs, const std::string& path) {
    std::string clean_path = trim_trailing_slash(path);
    if (clean_path == "/") return fs.root_dir;

    DirNode* node = fs.root_dir;
    size_t start = 1; 
    while (start < clean_path.size()) {
        size_t end = clean_path.find('/', start);
        std::string name = clean_path.substr(start, end - start);
        if (node->children.find(name) == node->children.end())
            return nullptr;
        node = node->children[name];
        if (end == std::string::npos) break;
        start = end + 1;
    }
    return node;
}

bool create_dir(OFSInstance& fs, const std::string& path) {
    std::string clean_path = trim_trailing_slash(path);
    if (clean_path == "/") return false;

    size_t last = clean_path.find_last_of('/');
    std::string parent_path = clean_path.substr(0, last);
    std::string name = clean_path.substr(last + 1);

    DirNode* parent = get_dir_node(fs, parent_path.empty() ? "/" : parent_path);
    if (!parent) {
        std::cerr << "[ERROR] Parent directory does not exist: "
                  << (parent_path.empty() ? "/" : parent_path) << "\n";
        return false;
    }
    if (parent->children.find(name) != parent->children.end()) {
        std::cerr << "[ERROR] Directory already exists: " << name << "\n";
        return false;
    }

    DirNode* new_dir = new DirNode(name, parent);
    parent->children[name] = new_dir;
    std::cout << "[INFO] Directory created: " << path << "\n";
    return true;
}

bool delete_dir(OFSInstance& fs, const std::string& path) {
    std::string clean_path = trim_trailing_slash(path);
    DirNode* dir = get_dir_node(fs, clean_path);
    if (!dir || dir == fs.root_dir) return false;

    if (!dir->children.empty() || !dir->files.empty()) {
        std::cerr << "[ERROR] Directory not empty: " << clean_path << "\n";
        return false;
    }

    DirNode* parent = dir->parent;
    parent->children.erase(dir->name);
    delete dir;
    std::cout << "[INFO] Directory deleted: " << path << "\n";
    return true;
}

bool list_dir(OFSInstance& fs, const std::string& path, std::vector<std::string>& entries) {
    DirNode* dir = get_dir_node(fs, path);
    if (!dir) return false;

    entries.clear();
    for (auto& c : dir->children) entries.push_back(c.first + "/");
    for (auto& f : dir->files) entries.push_back(f.first);
    return true;
}

bool dir_exists(OFSInstance& fs, const std::string& path) {
    return get_dir_node(fs, path) != nullptr;
}
