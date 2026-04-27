#include "TransactionContext.h"

TransactionContext::TransactionContext() 
    : state_(TransactionState::IDLE), has_changes_(false) {}

void TransactionContext::begin() {
    if (state_ == TransactionState::IDLE) {
        local_store_.clear();
        deleted_keys_.clear();
        state_ = TransactionState::ACTIVE;
        has_changes_ = false;
    }
}

void TransactionContext::commit() {
    if (state_ == TransactionState::ACTIVE && has_changes_) {
        auto& store = KeyValueStore::getInstance();
        for (const auto& [key, value] : local_store_) {
            store.set(key, value);
        }
        for (const auto& [key, _] : deleted_keys_) {
            store.remove(key);
        }
    }
    local_store_.clear();
    deleted_keys_.clear();
    state_ = TransactionState::IDLE;
}

void TransactionContext::rollback() {
    if (state_ == TransactionState::ACTIVE) {
        local_store_.clear();
        deleted_keys_.clear();
        state_ = TransactionState::IDLE; 
    }
}

std::optional<std::string> TransactionContext::get(const std::string& key) {
    if (state_ == TransactionState::ACTIVE) {
        if (deleted_keys_.find(key) != deleted_keys_.end()) {
            return std::nullopt;
        }
        auto it = local_store_.find(key);
        if (it != local_store_.end()) {
            return it->second;
        }
    }
    return KeyValueStore::getInstance().get(key);
}

void TransactionContext::set(const std::string& key, const std::string& value) {
    if (state_ == TransactionState::ACTIVE) {
        local_store_[key] = value;
        deleted_keys_.erase(key);
        has_changes_ = true;
    } else {
        KeyValueStore::getInstance().set(key, value);
    }
}

void TransactionContext::remove(const std::string& key) {
    if (state_ == TransactionState::ACTIVE) {
        local_store_.erase(key);
        deleted_keys_[key] = true;
        has_changes_ = true;
    } else {
        KeyValueStore::getInstance().remove(key);
    }
}

bool TransactionContext::exists(const std::string& key) {
    if (state_ == TransactionState::ACTIVE) {
        if (deleted_keys_.find(key) != deleted_keys_.end()) {
            return false;
        }
        if (local_store_.find(key) != local_store_.end()) {
            return true;
        }
    }
    return KeyValueStore::getInstance().exists(key);
}