#pragma once
#include <string>
#include <unordered_map>
#include <optional>
#include <shared_mutex>
#include <memory>  // <-- ДОБАВИТЬ для std::shared_ptr

class KeyValueStore {
public:
    static KeyValueStore& getInstance();
    
    std::optional<std::string> get(const std::string& key);
    void set(const std::string& key, const std::string& value);
    void remove(const std::string& key);
    bool exists(const std::string& key);
    
    std::unordered_map<std::string, std::string> getSnapshot();
    void applyChanges(const std::unordered_map<std::string, std::string>& changes);

private:
    KeyValueStore() = default;  // Приватный конструктор для Singleton
    // Разрешаем shared_ptr создавать объект через getInstance()
    friend std::shared_ptr<KeyValueStore> std::make_shared<KeyValueStore>();
    
    std::unordered_map<std::string, std::string> storage_;
    mutable std::shared_mutex mutex_;
};