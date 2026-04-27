#pragma once
#include <string>
#include <unordered_map>
#include <optional>
#include <memory>
#include <mutex>  // <-- ДОБАВИТЬ
#include "KeyValueStore.h"

enum class TransactionState {
    IDLE,
    ACTIVE,
    COMMITTED,
    ROLLED_BACK
};

class TransactionContext {
public:
    TransactionContext();
    
    void begin();
    void commit();
    void rollback();
    
    std::optional<std::string> get(const std::string& key);
    void set(const std::string& key, const std::string& value);
    void remove(const std::string& key);
    bool exists(const std::string& key);
    
    TransactionState getState() const { return state_; }
    void setState(TransactionState state) { state_ = state; }

private:
    std::unordered_map<std::string, std::string> local_store_;
    std::unordered_map<std::string, bool> deleted_keys_;
    TransactionState state_;
    bool has_changes_;
};