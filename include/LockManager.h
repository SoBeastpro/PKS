#pragma once
#include <string>
#include <mutex>
#include <unordered_map>

class LockManager {
public:
    void acquireReadLock(const std::string& key);
    void releaseReadLock(const std::string& key);
    void acquireWriteLock(const std::string& key);
    void releaseWriteLock(const std::string& key);
    void releaseAllLocks();

private:
    std::mutex global_mutex_;
    std::unordered_map<std::string, int> read_locks_;
    std::unordered_map<std::string, bool> write_locks_;
};