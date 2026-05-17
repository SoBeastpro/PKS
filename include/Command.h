#pragma once
#include "TransactionContext.h"
#include "LockManager.h"
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

// Базовый класс паттерна Command
class Command {
public:
    virtual ~Command() = default;
    virtual std::string execute(TransactionContext& tx) = 0;
};

// Конкретные команды бизнес-логики
class GetCommand : public Command {
    std::string key_;
public:
    explicit GetCommand(std::string key) : key_(std::move(key)) {}
    std::string execute(TransactionContext& tx) override {
        LockManager::getInstance().acquireReadLock(key_);
        auto val = tx.get(key_);
        LockManager::getInstance().releaseReadLock(key_);
        return val ? "VALUE: " + *val + "\n" : "NOT_FOUND\n";
    }
};

class SetCommand : public Command {
    std::string key_, value_;
public:
    SetCommand(std::string k, std::string v) : key_(std::move(k)), value_(std::move(v)) {}
    std::string execute(TransactionContext& tx) override {
        LockManager::getInstance().acquireWriteLock(key_);
        tx.set(key_, value_);
        LockManager::getInstance().releaseWriteLock(key_);
        return "OK\n";
    }
};

class DeleteCommand : public Command {
    std::string key_;
public:
    explicit DeleteCommand(std::string key) : key_(std::move(key)) {}
    std::string execute(TransactionContext& tx) override {
        LockManager::getInstance().acquireWriteLock(key_);
        tx.remove(key_);
        LockManager::getInstance().releaseWriteLock(key_);
        return "OK\n";
    }
};

class ExistsCommand : public Command {
    std::string key_;
public:
    explicit ExistsCommand(std::string key) : key_(std::move(key)) {}
    std::string execute(TransactionContext& tx) override {
        LockManager::getInstance().acquireReadLock(key_);
        bool res = tx.exists(key_);
        LockManager::getInstance().releaseReadLock(key_);
        return res ? "EXISTS\n" : "NOT_EXISTS\n";
    }
};

class BeginCommand : public Command {
public:
    std::string execute(TransactionContext& tx) override {
        if (tx.getStateName() == "ACTIVE") {
            return "ERROR: Transaction already active\n";
        }
        tx.begin();
        return "TRANSACTION_STARTED\n";
    }
};

class CommitCommand : public Command {
public:
    std::string execute(TransactionContext& tx) override {
        if (tx.getStateName() == "IDLE") {
            return "ERROR: No active transaction\n";
        }
        tx.commit();
        return "COMMITTED\n";
    }
};

class RollbackCommand : public Command {
public:
    std::string execute(TransactionContext& tx) override {
        if (tx.getStateName() == "IDLE") {
            return "ERROR: No active transaction\n";
        }
        tx.rollback();
        return "ROLLED_BACK\n";
    }
};

// Паттерн Interpreter: преобразует текст в объекты команд
class CommandParser {
public:
    static std::unique_ptr<Command> parse(const std::vector<std::string>& tokens) {
        if (tokens.empty()) return nullptr;
        
        std::string cmd = tokens[0];
        std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);
        
        if (cmd == "GET" && tokens.size() == 2) return std::make_unique<GetCommand>(tokens[1]);
        if (cmd == "SET" && tokens.size() == 3) return std::make_unique<SetCommand>(tokens[1], tokens[2]);
        if (cmd == "DELETE" && tokens.size() == 2) return std::make_unique<DeleteCommand>(tokens[1]);
        if (cmd == "EXISTS" && tokens.size() == 2) return std::make_unique<ExistsCommand>(tokens[1]);
        if (cmd == "BEGIN" && tokens.size() == 1) return std::make_unique<BeginCommand>();
        if (cmd == "COMMIT" && tokens.size() == 1) return std::make_unique<CommitCommand>();
        if (cmd == "ROLLBACK" && tokens.size() == 1) return std::make_unique<RollbackCommand>();
        
        return nullptr;
    }
};