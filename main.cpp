#include "Server.h"
#include <iostream>
#include <signal.h>
#include <memory>

std::unique_ptr<Server> global_server;

void signalHandler(int) {
    if (global_server) {
        std::cout << "\n[System] Shutting down server...\n";
        global_server->stop();
    }
}

int main() {
    signal(SIGINT, signalHandler);
    
    uint16_t port = 8081;
    std::cout << "[System] Starting In-Memory Key-Value Server on port " << port << "...\n";
    
    global_server = std::make_unique<Server>(port);
    global_server->start();
    
    return 0;
}