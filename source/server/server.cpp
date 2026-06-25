#include "server.h"
#include "request_handler.h"
#include "fs_init.h"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 4096
#define BACKLOG 20

OFSServer::OFSServer(int port) : server_port(port), running(false), server_socket(-1) {
}

OFSServer::~OFSServer() {
    stop();
}

bool OFSServer::initialize(const std::string& config_path, const std::string& omni_path) {
    if (!fs_init(fs_instance, config_path, omni_path)) {
        std::cerr << "[SERVER] Failed to initialize file system\n";
        return false;
    }
    
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        std::cerr << "[SERVER] Failed to create socket\n";
        return false;
    }
    
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "[SERVER] setsockopt failed\n";
        close(server_socket);
        return false;
    }
    
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(server_port);
    
    if (bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "[SERVER] Bind failed\n";
        close(server_socket);
        return false;
    }
    
    if (listen(server_socket, BACKLOG) < 0) {
        std::cerr << "[SERVER] Listen failed\n";
        close(server_socket);
        return false;
    }
    
    std::cout << "[SERVER] Server initialized on port " << server_port << std::endl;
    return true;
}

void OFSServer::start() {
    if (running) return;
    
    running = true;
    
    acceptor_thread = std::thread(&OFSServer::acceptor_loop, this);
    request_processor_thread = std::thread(&OFSServer::request_processor_loop, this);
    response_sender_thread = std::thread(&OFSServer::response_sender_loop, this);
    
    std::cout << "[SERVER] Server started successfully\n";
}

void OFSServer::stop() {
    if (!running) return;
    
    running = false;
    
    if (server_socket != -1) {
        close(server_socket);
        server_socket = -1;
    }
    
    {
        std::lock_guard<std::mutex> lock(clients_mutex);
        for (auto& client : connected_clients) {
            close(client.first);
        }
        connected_clients.clear();
    }
    
    ClientRequest wake_req;
    wake_req.client_socket = -1;
    request_queue.push(wake_req);
    
    ClientResponse wake_resp;
    wake_resp.client_socket = -1;
    response_queue.push(wake_resp);
    
    if (acceptor_thread.joinable()) acceptor_thread.join();
    if (request_processor_thread.joinable()) request_processor_thread.join();
    if (response_sender_thread.joinable()) response_sender_thread.join();
    
    for (auto& thread : client_threads) {
        if (thread.joinable()) thread.join();
    }
    client_threads.clear();
    
    std::cout << "[SERVER] Server stopped\n";
}

void OFSServer::acceptor_loop() {
    std::cout << "[SERVER] Acceptor thread started\n";
    
    while (running) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        
        int client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_len);
        
        if (client_socket < 0) {
            if (running) {
                std::cerr << "[SERVER] Accept failed\n";
            }
            continue;
        }
        
        {
            std::lock_guard<std::mutex> lock(clients_mutex);
            connected_clients[client_socket] = true;
        }
        
        client_threads.emplace_back(&OFSServer::client_handler, this, client_socket);
        
        std::cout << "[SERVER] New client connected: " 
                  << inet_ntoa(client_addr.sin_addr) << ":" 
                  << ntohs(client_addr.sin_port) << std::endl;
    }
}

void OFSServer::client_handler(int client_socket) {
    char buffer[MAX_BUFFER_SIZE];
    
    while (running) {
        memset(buffer, 0, MAX_BUFFER_SIZE);
        
        ssize_t bytes_received = recv(client_socket, buffer, MAX_BUFFER_SIZE - 1, 0);
        
        if (bytes_received <= 0) {
            break;
        }
        
        std::string request_json(buffer, bytes_received);
        std::cout << "[SERVER] Received request: " << request_json << std::endl;
        
        ClientRequest request;
        request.raw_json = request_json;
        request.client_socket = client_socket;
        request.request_id = "req_" + std::to_string(time(nullptr)); // Simple ID
        
        request_queue.push(request);
    }
    
    cleanup_client(client_socket);
}

void OFSServer::request_processor_loop() {
    std::cout << "[SERVER] Request processor thread started\n";
    
    while (running) {
        ClientRequest request = request_queue.pop();
        if (!running) break;
        
        process_request(request);
    }
}

void OFSServer::response_sender_loop() {
    std::cout << "[SERVER] Response sender thread started\n";
    
    while (running) {
        ClientResponse response = response_queue.pop();
        if (!running) break;
        
        send_response(response);
    }
}

void OFSServer::process_request(const ClientRequest& request) {
    std::string response_json = handle_request(fs_instance, request.raw_json);
    
    ClientResponse response;
    response.json_response = response_json;
    response.client_socket = request.client_socket;
    
    response_queue.push(response);
}

void OFSServer::send_response(const ClientResponse& response) {
    if (response.client_socket == -1) {
        return; // Wake-up response
    }
    
    std::string response_with_newline = response.json_response + "\n";
    ssize_t bytes_sent = send(response.client_socket, 
                             response_with_newline.c_str(), 
                             response_with_newline.length(), 0);
    
    if (bytes_sent < 0) {
        std::cerr << "[SERVER] Failed to send response to client\n";
        cleanup_client(response.client_socket);
    } else {
        std::cout << "[SERVER] Sent response: " << response.json_response << std::endl;
    }
}

void OFSServer::cleanup_client(int client_socket) {
    {
        std::lock_guard<std::mutex> lock(clients_mutex);
        connected_clients.erase(client_socket);
    }
    
    close(client_socket);
    std::cout << "[SERVER] Client disconnected: " << client_socket << std::endl;
}