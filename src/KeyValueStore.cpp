#include "KeyValueStore.h"
#include <mutex>

KeyValueStore& KeyValueStore::getInstance() {
    static KeyValueStore instance;
    return instance;
}

std::optional<std::string> KeyValueStore::get(const std::string& key) {
    std::shared_lock<std::shared_mutex> lock(mutex_); // Разрешаем параллельное чтение
    auto it = storage_.find(key);
    if (it != storage_.end()) {
        return it->second;
    }
    return std::nullopt;
}

void KeyValueStore::set(const std::string& key, const std::string& value) {
    std::unique_lock<std::shared_mutex> lock(mutex_); // Эксклюзивная запись
    storage_[key] = value;
}

void KeyValueStore::remove(const std::string& key) {
    std::unique_lock<std::shared_mutex> lock(mutex_); // Эксклюзивное удаление
    storage_.erase(key);
}

bool KeyValueStore::exists(const std::string& key) {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    return storage_.find(key) != storage_.end();
}