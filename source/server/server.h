#ifndef SERVER_H
#define SERVER_H

#include "ofs_instance.h"
#include "fifo_queue.h"
#include "worker.h"
#include <thread>
#include <mutex>
#include <atomic>
#include <unordered_map>
#include <netinet/in.h>

struct ClientRequest {
    std::string raw_json;
    int client_socket;
    std::string request_id;
};

struct ClientResponse {
    std::string json_response;
    int client_socket;
};

class OFSServer {
private:
    int server_port;
    std::atomic<bool> running;
    int server_socket;
    
    OFSInstance fs_instance;
    FIFOQueue<ClientRequest> request_queue;
    FIFOQueue<ClientResponse> response_queue;
    
    std::thread acceptor_thread;
    std::thread request_processor_thread;
    std::thread response_sender_thread;
    std::vector<std::thread> client_threads;
    
    std::mutex clients_mutex;
    std::unordered_map<int, bool> connected_clients;

public:
    OFSServer(int port = 8080);
    ~OFSServer();
    
    bool initialize(const std::string& config_path, const std::string& omni_path);
    void start();
    void stop();
    
private:
    void acceptor_loop();
    void client_handler(int client_socket);
    void request_processor_loop();
    void response_sender_loop();
    void process_request(const ClientRequest& request);
    void send_response(const ClientResponse& response);
    void cleanup_client(int client_socket);
};

#endif