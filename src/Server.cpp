#include "Server.h"
#include "ClientHandler.h"
#include <iostream>
#ifdef _WIN32
    #include <ws2tcpip.h>
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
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
    
#ifdef _WIN32
    if (server_socket_ == INVALID_SOCKET) {
        std::cerr << "Failed to create socket: " << WSAGetLastError() << "\n";
        return;
    }
#else
    if (server_socket_ < 0) {  // <-- Для Linux
        std::cerr << "Failed to create socket\n";
        return;
    }
#endif
    
    int opt = 1;
    setsockopt(server_socket_, SOL_SOCKET, SO_REUSEADDR, 
#ifdef _WIN32
               (const char*)&opt, sizeof(opt)
#else
               &opt, sizeof(opt)
#endif
    );
    
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port_);
    
    if (bind(server_socket_, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Bind failed\n";
        return;
    }
    
    if (listen(server_socket_, 5) < 0) {
        std::cerr << "Listen failed\n";
        return;
    }
    
    std::cout << "Server listening on port " << port_ << "\n";
    
    running_ = true;
    acceptConnections();
}

void Server::stop() {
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
}

void Server::acceptConnections() {
    while (running_) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        
        SOCKET client_socket = accept(server_socket_, (sockaddr*)&client_addr, &client_len);
        
#ifdef _WIN32
        if (client_socket != INVALID_SOCKET) {  // <-- ИСПРАВЛЕНО
#else
        if (client_socket >= 0) {  // <-- Для Linux
#endif
            std::cout << "New client connected\n";
            clients_.emplace_back(&Server::handleClient, this, client_socket);
            clients_.back().detach();
        }
    }
}

void Server::handleClient(SOCKET client_socket) {
    ClientHandler handler(client_socket);
    handler.handleClient();
}