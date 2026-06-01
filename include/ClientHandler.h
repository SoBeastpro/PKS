#pragma once
#include "Server.h"
#include "TransactionContext.h"
#include <string>
#include <vector>

#ifdef _WIN32
    #include <winsock2.h>
#else
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
#endif

class ClientHandler {
public:
    explicit ClientHandler(SOCKET client_socket);
    void handleClient();

private:
    std::string processCommand(const std::string& command);
    std::vector<std::string> tokenize(const std::string& str);
    std::string trim(const std::string& str);

    SOCKET client_socket_;
    TransactionContext transaction_;
};