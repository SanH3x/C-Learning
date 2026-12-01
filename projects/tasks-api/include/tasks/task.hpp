#pragma once

#include <optional>
#include <string>

namespace tasks {

struct Task {
    long long id = 0;
    std::string title;
    std::string description;
    bool done = false;
    std::string created_at;  // ISO-8601 UTC, ex.: 2026-11-09T20:15:00Z
};

// Campos opcionais: usado tanto em PUT (substituição) quanto em PATCH (parcial).
struct TaskPatch {
    std::optional<std::string> title;
    std::optional<std::string> description;
    std::optional<bool> done;
};

}  // namespace tasks
