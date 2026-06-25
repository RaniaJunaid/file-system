// #include <iostream>
// #include "fs_init.h"

// int main() {
//     OFSInstance fs;
//     std::string uconf = "./configs/studentid.uconf";
//     std::string omni = "./omni_files/studentid.omni";

//     if (fs_init(fs, uconf, omni)) {
//         std::cout << "FS initialized successfully.\n";
//     } else {
//         std::cerr << "FS initialization failed.\n";
//     }

//     return 0;
// }
#include <iostream>
#include <vector>
#include <string>
#include <fstream>

#include "ofs_instance.h"
#include "file_ops.h"

using namespace std;

int main() {
    OFSInstance fs;

    fs.omni_filename = "test.omni";

    fs.config.block_size = 64;
    fs.config.header_size = 1024;

    fs.free_blocks_bitmap.resize(100, false); 

    fstream omni(fs.omni_filename, ios::out | ios::binary);
    omni.seekp(fs.config.header_size + fs.config.block_size * 100);
    omni.write("", 1);
    omni.close();

    string input;
    cout << "Enter data to store in file: ";
    getline(cin, input);

    vector<char> data(input.begin(), input.end());

    if (!create_file(fs, "/test.txt", "admin", data.size(), data)) {
        cout << "File creation failed\n";
        return 0;
    }

    cout << "File created successfully.\n";

    cout << "\nEncrypted data stored in .omni:\n";

    FileEntry& entry = fs.inode_table[fs.path_to_inode["/test.txt"]];
    uint32_t* blocks = reinterpret_cast<uint32_t*>(entry.reserved);

    ifstream omni_read(fs.omni_filename, ios::binary);

    for (uint32_t i = 0; i < blocks[0]; i++) {
        uint64_t offset = fs.config.header_size + blocks[i+1] * fs.config.block_size;
        omni_read.seekg(offset);

        char buffer[64];
        omni_read.read(buffer, fs.config.block_size);

        for (int j = 0; j < fs.config.block_size; j++) {
            if (buffer[j] == '\0') break;
            cout << hex << (int)(unsigned char)buffer[j] << " ";
        }
    }
    omni_read.close();

    cout << "\n\n";

    vector<char> output;
    read_file(fs, "/test.txt", output);

    cout << "Decrypted data after read:\n";
    for (char c : output) cout << c;
    cout << endl;

    return 0;
}
