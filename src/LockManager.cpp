#include "LockManager.h"

void LockManager::acquireReadLock(const std::string& key) {
    std::lock_guard<std::mutex> lock(global_mutex_);
    read_locks_[key]++;
}

void LockManager::releaseReadLock(const std::string& key) {
    std::lock_guard<std::mutex> lock(global_mutex_);
    if (--read_locks_[key] == 0) {
        read_locks_.erase(key);
    }
}

void LockManager::acquireWriteLock(const std::string& key) {
    std::lock_guard<std::mutex> lock(global_mutex_);
    while (write_locks_[key]) {
        // Ждем освобождения
    }
    write_locks_[key] = true;
}

void LockManager::releaseWriteLock(const std::string& key) {
    std::lock_guard<std::mutex> lock(global_mutex_);
    write_locks_[key] = false;
}

void LockManager::releaseAllLocks() {
    std::lock_guard<std::mutex> lock(global_mutex_);
    read_locks_.clear();
    write_locks_.clear();
}