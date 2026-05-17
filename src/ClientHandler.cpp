#include "ClientHandler.h"
#include "Command.h"
#include <sstream>
#include <algorithm>
#include <iostream>

#ifdef _WIN32
    #include <ws2tcpip.h>
#else
    #include <unistd.h>
#endif

ClientHandler::ClientHandler(SOCKET client_socket) : client_socket_(client_socket) {}

void ClientHandler::handleClient() {
    char buffer[1024];
    while (true) {
        int bytes_received = recv(client_socket_, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            break;
        }
        buffer[bytes_received] = '\0';
        
        std::string command = trim(std::string(buffer));
        if (command.empty()) continue;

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
    std::cout << "[Network] Client disconnected.\n";
}

std::string ClientHandler::processCommand(const std::string& command) {
    auto tokens = tokenize(command);
    
    // Паттерн Interpreter: разбираем токены и строим объект команды
    auto command_obj = CommandParser::parse(tokens);
    
    if (!command_obj) {
        return "ERROR: Unknown or syntax invalid command\n";
    }
    
    // Паттерн Command: инкапсулированное выполнение бизнес-логики
    return command_obj->execute(transaction_);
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