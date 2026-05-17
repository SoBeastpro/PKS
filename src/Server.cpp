#include "Server.h"
#include "ClientHandler.h"
#include <iostream>

#ifdef _WIN32
    #include <ws2tcpip.h>
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
#endif

Server::Server(uint16_t port) : port_(port), running_(false) {
#ifdef _WIN32
    WSADATA wsa_data;
    WSAStartup(MAKEWORD(2, 2), &wsa_data);
#endif
}

Server::~Server() {
    stop();
#ifdef _WIN32
    WSACleanup();
#endif
}

void Server::start() {
    server_socket_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_ == INVALID_SOCKET) {
        std::cerr << "[Error] Failed to create socket\n";
        return;
    }
    
    int opt = 1;
#ifdef _WIN32
    setsockopt(server_socket_, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));
#else
    setsockopt(server_socket_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif
    
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port_);
    
    if (bind(server_socket_, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "[Error] Bind failed on port " << port_ << "\n";
        return;
    }
    
    if (listen(server_socket_, 5) < 0) {
        std::cerr << "[Error] Listen failed\n";
        return;
    }
    
    std::cout << "[System] Server started successfully. Waiting for connections...\n";
    running_ = true;
    acceptConnections();
}

void Server::stop() {
    if (!running_) return;
    running_ = false;
    
#ifdef _WIN32
    closesocket(server_socket_);
#else
    close(server_socket_);
#endif
    
    for (auto& client : clients_) {
        if (client.joinable()) {
            client.join();
        }
    }
    clients_.clear();
    std::cout << "[System] Server stopped.\n";
}

void Server::acceptConnections() {
    while (running_) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        SOCKET client_socket = accept(server_socket_, (sockaddr*)&client_addr, &client_len);
        
        if (client_socket != INVALID_SOCKET && running_) {
            std::cout << "[Network] New client connected.\n";
            clients_.emplace_back(&Server::handleClient, this, client_socket);
        }
    }
}

void Server::handleClient(SOCKET client_socket) {
    std::cout << "[Thread] Worker thread spawned for client socket: " << client_socket << "\n";
    ClientHandler handler(client_socket);
    handler.handleClient();
    std::cout << "[Thread] Worker thread destroyed for client socket: " << client_socket << "\n";
}