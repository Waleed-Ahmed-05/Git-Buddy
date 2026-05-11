#include "DatabaseService.h"
#include <iostream>

sqlite3* DatabaseService::s_db = nullptr;
std::mutex DatabaseService::s_mutex;

bool DatabaseService::Initialize() {
    try {
        std::lock_guard<std::mutex> lock(s_mutex);
        
        int rc = sqlite3_open("gitbuddy_history.db", &s_db);
        if (rc) {
            std::cerr << "[Database] Can't open database: " << sqlite3_errmsg(s_db) << "\n";
            return false;
        }

        const char* sql = "CREATE TABLE IF NOT EXISTS history ("
                        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,"
                        "command TEXT,"
                        "branch TEXT,"
                        "snapshot_path TEXT);";

        char* errMsg = nullptr;
        rc = sqlite3_exec(s_db, sql, nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK) {
            std::cerr << "[Database] SQL error: " << errMsg << "\n";
            sqlite3_free(errMsg);
            return false;
        }

        return true;
    } catch (...) {
        std::cerr << "[Database] Critical exception during init\n";
        return false;
    }
}

void DatabaseService::Shutdown() {
    std::lock_guard<std::mutex> lock(s_mutex);
    if (s_db) {
        sqlite3_close(s_db);
        s_db = nullptr;
    }
}

bool DatabaseService::LogHistory(const std::string& command, const std::string& branch, const std::string& snapshot_path) {
    std::lock_guard<std::mutex> lock(s_mutex);
    if (!s_db) return false;

    const char* sql = "INSERT INTO history (command, branch, snapshot_path) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt;
    
    if (sqlite3_prepare_v2(s_db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, command.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, branch.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, snapshot_path.c_str(), -1, SQLITE_TRANSIENT);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);

    return success;
}

std::vector<HistoryEntry> DatabaseService::GetHistory(int limit) {
    std::lock_guard<std::mutex> lock(s_mutex);
    std::vector<HistoryEntry> history;
    if (!s_db) return history;

    std::string sql = "SELECT id, timestamp, command, branch, snapshot_path FROM history ORDER BY id DESC LIMIT " + std::to_string(limit) + ";";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(s_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            HistoryEntry entry;
            entry.id = sqlite3_column_int(stmt, 0);
            entry.timestamp = (const char*)sqlite3_column_text(stmt, 1);
            entry.command = (const char*)sqlite3_column_text(stmt, 2);
            entry.branch = (const char*)sqlite3_column_text(stmt, 3);
            const char* path = (const char*)sqlite3_column_text(stmt, 4);
            entry.snapshot_path = path ? path : "";
            history.push_back(entry);
        }
        sqlite3_finalize(stmt);
    }

    return history;
}

bool DatabaseService::ClearHistory() {
    std::lock_guard<std::mutex> lock(s_mutex);
    if (!s_db) return false;

    return sqlite3_exec(s_db, "DELETE FROM history;", nullptr, nullptr, nullptr) == SQLITE_OK;
}
