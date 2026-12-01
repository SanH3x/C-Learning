#pragma once

#include <sqlite3.h>

#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include "tasks/task.hpp"

namespace tasks {

// Camada de acesso ao SQLite. Uma conexão única protegida por mutex,
// com prepared statements (sem concatenar SQL => sem SQL injection).
// Lança std::runtime_error em falhas do SQLite.
class Database {
public:
    // `path` pode ser um arquivo ou ":memory:" (útil em testes).
    explicit Database(const std::string& path);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    Task create(const std::string& title, const std::string& description, bool done = false);
    std::vector<Task> list(std::optional<bool> done, int limit, int offset);
    std::optional<Task> get(long long id);
    std::optional<Task> update(long long id, const TaskPatch& patch);
    bool remove(long long id);

private:
    void exec(const char* sql);
    std::optional<Task> get_unlocked(long long id);

    sqlite3* db_ = nullptr;
    std::mutex mutex_;
};

}  // namespace tasks
