#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <unordered_map>
#include <cstdint>
#include "../include/ofs_types.h"
#include "config_struct.h" 


class ConfigParser {
public:
    Config config;

    bool load(const std::string& path);
    bool parseLine(const std::string& line);
    bool validate();

    std::string trim(const std::string& s);
    std::string last_error;

    const std::string& getLastError() const { return last_error; }
    const Config& getConfig() const { return config; }
};

#endif
