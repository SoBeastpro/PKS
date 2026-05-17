#include "LockManager.h"

LockManager& LockManager::getInstance() {
    static LockManager instance;
    return instance;
}

void LockManager::acquireReadLock(const std::string& key) {
    std::unique_lock<std::mutex> lock(global_mutex_);
    cv_.wait(lock, [this, &key]() { return !write_locks_[key]; });
    read_locks_[key]++;
}

void LockManager::releaseReadLock(const std::string& key) {
    std::unique_lock<std::mutex> lock(global_mutex_);
    if (--read_locks_[key] == 0) {
        read_locks_.erase(key);
    }
    cv_.notify_all();
}

void LockManager::acquireWriteLock(const std::string& key) {
    std::unique_lock<std::mutex> lock(global_mutex_);
    cv_.wait(lock, [this, &key]() { 
        return read_locks_[key] == 0 && !write_locks_[key]; 
    });
    write_locks_[key] = true;
}

void LockManager::releaseWriteLock(const std::string& key) {
    std::unique_lock<std::mutex> lock(global_mutex_);
    write_locks_[key] = false;
    cv_.notify_all();
}