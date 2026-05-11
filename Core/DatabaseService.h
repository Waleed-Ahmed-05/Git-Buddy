#pragma once
#include <string>
#include <vector>
#include <mutex>
#include "../ThirdParty/sqlite/sqlite3.h"

struct HistoryEntry {
    int id;
    std::string timestamp;
    std::string command;
    std::string branch;
    std::string snapshot_path;
};

class DatabaseService {
public:
    static bool Initialize();
    static void Shutdown();

    static bool LogHistory(const std::string& command, const std::string& branch, const std::string& snapshot_path = "");
    static std::vector<HistoryEntry> GetHistory(int limit = 50);
    static bool ClearHistory();

private:
    static sqlite3* s_db;
    static std::mutex s_mutex;
};
