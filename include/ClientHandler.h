#pragma once
#include <string>
#include <vector>      // <-- ДОБАВИТЬ
#include <algorithm>   // <-- ДОБАВИТЬ для std::transform
#ifdef _WIN32
    #include <winsock2.h>
#else
    #include <sys/socket.h>
#endif
#include "TransactionContext.h"
#include "KeyValueStore.h"

class ClientHandler {
public:
    ClientHandler(SOCKET client_socket);
    void handleClient();

private:
    std::string processCommand(const std::string& command);
    std::string handleGet(const std::string& key);
    std::string handleSet(const std::string& key, const std::string& value);
    std::string handleDelete(const std::string& key);
    std::string handleExists(const std::string& key);
    std::string handleBegin();
    std::string handleCommit();
    std::string handleRollback();
    
    std::vector<std::string> tokenize(const std::string& str);
    std::string trim(const std::string& str);
    
    SOCKET client_socket_;
    TransactionContext transaction_;
    // Используем ссылку на глобальный Singleton, а не shared_ptr
    KeyValueStore& store_;
};