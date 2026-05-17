#pragma once
#include <vector>
#include <thread>
#include <atomic>
#include <cstdint>

#ifdef _WIN32
    #include <winsock2.h>
    typedef int socklen_t;
#else
    typedef int SOCKET;
    #define INVALID_SOCKET (-1)
#endif

class Server {
public:
    explicit Server(uint16_t port);
    ~Server();

    void start();
    void stop();

private:
    void acceptConnections();
    void handleClient(SOCKET client_socket);

    uint16_t port_;
    SOCKET server_socket_ = INVALID_SOCKET;
    std::atomic<bool> running_;
    std::vector<std::thread> clients_;
};