#pragma once
#include <string>
#include <unordered_map>
#include <mutex>
#include <condition_variable>

// Паттерн Singleton для безопасного управления блокировками ключей
class LockManager {
public:
    static LockManager& getInstance();

    LockManager(const LockManager&) = delete;
    LockManager& operator=(const LockManager&) = delete;

    void acquireReadLock(const std::string& key);
    void releaseReadLock(const std::string& key);
    void acquireWriteLock(const std::string& key);
    void releaseWriteLock(const std::string& key);

private:
    LockManager() = default;

    std::mutex global_mutex_;
    std::condition_variable cv_;
    std::unordered_map<std::string, int> read_locks_;
    std::unordered_map<std::string, bool> write_locks_;
};