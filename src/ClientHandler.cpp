#include "ClientHandler.h"
#include <sstream>
#include <algorithm>
#include <vector>    // <-- ДОБАВИТЬ
#include <iostream>  // <-- ДОБАВИТЬ для отладки
#ifdef _WIN32
    #include <ws2tcpip.h>
#else
    #include <unistd.h>
    #include <cstring>
#endif

ClientHandler::ClientHandler(SOCKET client_socket)
    : client_socket_(client_socket), 
      store_(KeyValueStore::getInstance()) {} 

void ClientHandler::handleClient() {
    char buffer[1024];
    while (true) {
        int bytes_received = recv(client_socket_, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            break;
        }
        buffer[bytes_received] = '\0';
        
        std::string raw_command(buffer);
        std::string command = trim(raw_command);

        if (command.empty()) {
            continue; 
        }

        std::string response = processCommand(command);

        if (!response.empty()) {
            send(client_socket_, response.c_str(), response.length(), 0);
        }
    }
    
#ifdef _WIN32
    closesocket(client_socket_);
#else
    close(client_socket_);
#endif
}

std::string ClientHandler::processCommand(const std::string& command) {
    auto tokens = tokenize(command);
    if (tokens.empty()) {
        return "ERROR: Empty command\n";
    }
    
    std::string cmd = tokens[0];
    std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);
    
    if (cmd == "GET" && tokens.size() == 2) {
        return handleGet(tokens[1]);
    } else if (cmd == "SET" && tokens.size() == 3) {
        return handleSet(tokens[1], tokens[2]);
    } else if (cmd == "DELETE" && tokens.size() == 2) {
        return handleDelete(tokens[1]);
    } else if (cmd == "EXISTS" && tokens.size() == 2) {
        return handleExists(tokens[1]);
    } else if (cmd == "BEGIN") {
        return handleBegin();
    } else if (cmd == "COMMIT") {
        return handleCommit();
    } else if (cmd == "ROLLBACK") {
        return handleRollback();
    } else {
        return "ERROR: Unknown command\n";
    }
}

std::string ClientHandler::handleGet(const std::string& key) {
    auto value = transaction_.get(key);
    if (value.has_value()) {
        return "VALUE: " + value.value() + "\n";
    }
    return "NOT_FOUND\n";
}

std::string ClientHandler::handleSet(const std::string& key, const std::string& value) {
    transaction_.set(key, value);
    return "OK\n";
}

std::string ClientHandler::handleDelete(const std::string& key) {
    transaction_.remove(key);
    return "OK\n";
}

std::string ClientHandler::handleExists(const std::string& key) {
    return transaction_.exists(key) ? "EXISTS\n" : "NOT_EXISTS\n";
}

std::string ClientHandler::handleBegin() {
    if (transaction_.getState() == TransactionState::IDLE) {
        transaction_.begin();
        return "TRANSACTION_STARTED\n";
    }
    return "ERROR: Transaction already active\n";
}

std::string ClientHandler::handleCommit() {
    if (transaction_.getState() == TransactionState::ACTIVE) {
        transaction_.commit();
        return "COMMITTED\n";
    }
    return "ERROR: No active transaction\n";
}

std::string ClientHandler::handleRollback() {
    if (transaction_.getState() == TransactionState::ACTIVE) {
        transaction_.rollback();
        return "ROLLED_BACK\n";
    }
    return "ERROR: No active transaction\n";
}

std::vector<std::string> ClientHandler::tokenize(const std::string& str) {
    std::vector<std::string> tokens;
    std::istringstream iss(str);
    std::string token;
    while (iss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string ClientHandler::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}