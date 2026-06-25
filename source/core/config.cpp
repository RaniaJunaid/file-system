#include "config.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include "../include/ofs_types.h"

std::string ConfigParser::trim(const std::string& s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");

    if (start == std::string::npos)
        return "";

    return s.substr(start, end - start + 1);
}

bool ConfigParser::parseLine(const std::string& line_raw)
{
    std::string line = trim(line_raw);

    if (line.empty() || line[0] == '#')
        return true;

    size_t eq = line.find('=');
    if (eq == std::string::npos)
    {
        last_error = "Invalid line: " + line;
        return false;
    }

    std::string key = trim(line.substr(0, eq));
    std::string value_str = trim(line.substr(eq + 1));

    uint64_t value = 0;
    try {
        value = std::stoull(value_str);
    } catch (...) {
        last_error = "Invalid numeric value for: " + key;
        return false;
    }

    if (key == "total_size") config.total_size = value;
    else if (key == "header_size") config.header_size = value;
    else if (key == "block_size") config.block_size = value;
    else if (key == "max_filename_length") config.max_filename_length = value;
    else if (key == "max_files") config.max_files = value;
    else if (key == "max_users") config.max_users = value;
    else {
        last_error = "Unknown config key: " + key;
        return false;
    }

    return true;
}

bool ConfigParser::validate()
{
    if (config.header_size != sizeof(OMNIHeader)) {
        last_error = "header_size mismatch. Expected " +
                      std::to_string(sizeof(OMNIHeader));
        return false;
    }

    if (config.block_size == 0) {
        last_error = "block_size must be > 0";
        return false;
    }

    if (config.max_filename_length == 0) {
        last_error = "max_filename_length must be > 0";
        return false;
    }

    if (config.total_size < config.header_size + config.block_size) {
        last_error = "total_size too small. Must be >= header + 1 block";
        return false;
    }

    return true;
}

bool ConfigParser::load(const std::string& path)
{
    std::ifstream file(path);
    if (!file.is_open()) {
        last_error = "Can't open config file: " + path;
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (!parseLine(line))
            return false;
    }

    return validate();
}
