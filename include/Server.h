#pragma once
#include <vector>
#include <thread>
#include <memory>
#ifdef _WIN32
    #include <winsock2.h>
#else
    #include <sys/socket.h>
#endif

class Server {
public:
    Server(uint16_t port);
    ~Server();
    
    void start();
    void stop();

private:
    void acceptConnections();
    void handleClient(SOCKET client_socket);
    
    uint16_t port_;
    SOCKET server_socket_;
    std::vector<std::thread> clients_;
    bool running_;
};