#pragma once
#include <string>
#include <unordered_map>
#include <shared_mutex>
#include <optional>

// Паттерн Singleton (Одиночка) для центрального хранилища
class KeyValueStore {
public:
    static KeyValueStore& getInstance();

    // Запрещаем копирование и присваивание
    KeyValueStore(const KeyValueStore&) = delete;
    KeyValueStore& operator=(const KeyValueStore&) = delete;

    std::optional<std::string> get(const std::string& key);
    void set(const std::string& key, const std::string& value);
    void remove(const std::string& key);
    bool exists(const std::string& key);

private:
    KeyValueStore() = default; // Приватный конструктор
    ~KeyValueStore() = default;

    std::unordered_map<std::string, std::string> storage_;
    std::shared_mutex mutex_; // RW-блокировка для многопоточности
};