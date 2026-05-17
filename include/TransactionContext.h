#pragma once
#include "KeyValueStore.h"
#include <string>
#include <unordered_map>
#include <memory>
#include <optional>

class TransactionContext;

// Интерфейс паттерна State
class ITransactionState {
public:
    virtual ~ITransactionState() = default;
    virtual void begin(TransactionContext& ctx) = 0;
    virtual void commit(TransactionContext& ctx) = 0;
    virtual void rollback(TransactionContext& ctx) = 0;
    virtual std::optional<std::string> get(TransactionContext& ctx, const std::string& key) = 0;
    virtual void set(TransactionContext& ctx, const std::string& key, const std::string& value) = 0;
    virtual void remove(TransactionContext& ctx, const std::string& key) = 0;
    virtual bool exists(TransactionContext& ctx, const std::string& key) = 0;
    virtual std::string getName() const = 0;
};

// Контекст транзакции (управляет жизненным циклом и хранит локальные изменения)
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

    // Вспомогательные методы для классов-состояний
    void changeState(std::unique_ptr<ITransactionState> new_state);
    std::unordered_map<std::string, std::string>& getLocalStore() { return local_store_; }
    std::unordered_map<std::string, bool>& getDeletedKeys() { return deleted_keys_; }
    void clearLocal() { local_store_.clear(); deleted_keys_.clear(); }
    std::string getStateName() const { return state_->getName(); }

private:
    std::unique_ptr<ITransactionState> state_;
    std::unordered_map<std::string, std::string> local_store_;
    std::unordered_map<std::string, bool> deleted_keys_;
};

// Состояние: Нет активной транзакции
class IdleState : public ITransactionState {
public:
    void begin(TransactionContext& ctx) override;
    void commit(TransactionContext&) override {}
    void rollback(TransactionContext&) override {}
    std::optional<std::string> get(TransactionContext&, const std::string& key) override;
    void set(TransactionContext&, const std::string& key, const std::string& value) override;
    void remove(TransactionContext&, const std::string& key) override;
    bool exists(TransactionContext&, const std::string& key) override;
    std::string getName() const override { return "IDLE"; }
};

// Состояние: Транзакция активна
class ActiveState : public ITransactionState {
public:
    void begin(TransactionContext&) override {}
    void commit(TransactionContext& ctx) override;
    void rollback(TransactionContext& ctx) override;
    std::optional<std::string> get(TransactionContext& ctx, const std::string& key) override;
    void set(TransactionContext& ctx, const std::string& key, const std::string& value) override;
    void remove(TransactionContext& ctx, const std::string& key) override;
    bool exists(TransactionContext& ctx, const std::string& key) override;
    std::string getName() const override { return "ACTIVE"; }
};