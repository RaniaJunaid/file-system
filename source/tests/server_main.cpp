#include "server.h"
#include <iostream>
#include <csignal>
#include <cstdlib>

OFSServer* g_server = nullptr;

void signal_handler(int signal) {
    std::cout << "\n[SERVER] Received signal " << signal << ", shutting down...\n";
    if (g_server) {
        g_server->stop();
    }
    exit(0);
}

int main(int argc, char* argv[]) {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    std::string config_path = "configs/studentid.uconf";
    std::string omni_path = "omni_files/studentid.omni";
    int port = 8080;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-c" && i + 1 < argc) {
            config_path = argv[++i];
        } else if (arg == "-o" && i + 1 < argc) {
            omni_path = argv[++i];
        } else if (arg == "-p" && i + 1 < argc) {
            port = std::stoi(argv[++i]);
        }
    }
    
    std::cout << "=== OMNI File System Server ===\n";
    std::cout << "Config: " << config_path << "\n";
    std::cout << "OMNI File: " << omni_path << "\n";
    std::cout << "Port: " << port << "\n";
    std::cout << "Starting server...\n";
    
    OFSServer server(port);
    g_server = &server;
    
    if (!server.initialize(config_path, omni_path)) {
        std::cerr << "Failed to initialize server\n";
        return 1;
    }
    
    server.start();
    
    std::cout << "Server running. Press Ctrl+C to stop.\n";
    
   while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    

    return 0;
}