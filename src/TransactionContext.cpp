#include "TransactionContext.h"
#include <iostream>

// --- Реализация методов IdleState ---
void IdleState::begin(TransactionContext& ctx) {
    ctx.clearLocal();
    ctx.changeState(std::make_unique<ActiveState>());
}

std::optional<std::string> IdleState::get(TransactionContext&, const std::string& key) {
    return KeyValueStore::getInstance().get(key);
}

void IdleState::set(TransactionContext&, const std::string& key, const std::string& value) {
    KeyValueStore::getInstance().set(key, value);
}

void IdleState::remove(TransactionContext&, const std::string& key) {
    KeyValueStore::getInstance().remove(key);
}

bool IdleState::exists(TransactionContext&, const std::string& key) {
    return KeyValueStore::getInstance().exists(key);
}

// --- Реализация методов ActiveState ---
void ActiveState::commit(TransactionContext& ctx) {
    auto& store = KeyValueStore::getInstance();
    
    // Переносим локальные атомарные изменения в глобальную базу
    for (const auto& [key, value] : ctx.getLocalStore()) {
        store.set(key, value);
    }
    for (const auto& [key, _] : ctx.getDeletedKeys()) {
        store.remove(key);
    }
    
    ctx.clearLocal();
    ctx.changeState(std::make_unique<IdleState>());
}

void ActiveState::rollback(TransactionContext& ctx) {
    ctx.clearLocal();
    ctx.changeState(std::make_unique<IdleState>());
}

std::optional<std::string> ActiveState::get(TransactionContext& ctx, const std::string& key) {
    if (ctx.getDeletedKeys().find(key) != ctx.getDeletedKeys().end()) {
        return std::nullopt;
    }
    auto& local = ctx.getLocalStore();
    auto it = local.find(key);
    if (it != local.end()) {
        return it->second;
    }
    return KeyValueStore::getInstance().get(key);
}

void ActiveState::set(TransactionContext& ctx, const std::string& key, const std::string& value) {
    ctx.getLocalStore()[key] = value;
    ctx.getDeletedKeys().erase(key);
}

void ActiveState::remove(TransactionContext& ctx, const std::string& key) {
    ctx.getLocalStore().erase(key);
    ctx.getDeletedKeys()[key] = true;
}

bool ActiveState::exists(TransactionContext& ctx, const std::string& key) {
    if (ctx.getDeletedKeys().find(key) != ctx.getDeletedKeys().end()) {
        return false;
    }
    if (ctx.getLocalStore().find(key) != ctx.getLocalStore().end()) {
        return true;
    }
    return KeyValueStore::getInstance().exists(key);
}

// --- Реализация самого TransactionContext ---
TransactionContext::TransactionContext() {
    state_ = std::make_unique<IdleState>();
}

void TransactionContext::begin() { state_->begin(*this); }
void TransactionContext::commit() { state_->commit(*this); }
void TransactionContext::rollback() { state_->rollback(*this); }
std::optional<std::string> TransactionContext::get(const std::string& key) { return state_->get(*this, key); }
void TransactionContext::set(const std::string& key, const std::string& value) { state_->set(*this, key, value); }
void TransactionContext::remove(const std::string& key) { state_->remove(*this, key); }
bool TransactionContext::exists(const std::string& key) { return state_->exists(*this, key); }

void TransactionContext::changeState(std::unique_ptr<ITransactionState> new_state) {
    state_ = std::move(new_state);
}