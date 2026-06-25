#include <iostream>
#include "../core/config.h"

int main()
{
    ConfigParser parser;

    if (!parser.load("test.uconf")) {
        std::cerr << "[ERROR] " << parser.getLastError() << "\n";
        return 1;
    }

    const Config& c = parser.getConfig();

    std::cout << "total_size = " << c.total_size << "\n";
    std::cout << "header_size = " << c.header_size << "\n";
    std::cout << "block_size = " << c.block_size << "\n";
    std::cout << "max_filename_length = " << c.max_filename_length << "\n";
    std::cout << "max_files = " << c.max_files << "\n";
    std::cout << "max_users = " << c.max_users << "\n";

    std::cout << "✅ Config validation passed!\n";
    return 0;
}
