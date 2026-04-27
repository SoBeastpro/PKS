#include "KeyValueStore.h"
#include <mutex>  // <-- ДОБАВИТЬ для std::unique_lock, std::shared_lock

KeyValueStore& KeyValueStore::getInstance() {
    static KeyValueStore instance;
    return instance;
}

std::optional<std::string> KeyValueStore::get(const std::string& key) {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    auto it = storage_.find(key);
    if (it != storage_.end()) {
        return it->second;
    }
    return std::nullopt;
}

void KeyValueStore::set(const std::string& key, const std::string& value) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    storage_[key] = value;
}

void KeyValueStore::remove(const std::string& key) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    storage_.erase(key);
}

bool KeyValueStore::exists(const std::string& key) {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    return storage_.find(key) != storage_.end();
}

std::unordered_map<std::string, std::string> KeyValueStore::getSnapshot() {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    return storage_;
}

void KeyValueStore::applyChanges(const std::unordered_map<std::string, std::string>& changes) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    for (const auto& [key, value] : changes) {
        storage_[key] = value;
    }
}