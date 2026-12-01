#pragma once

#include <crow/json.h>

#include <cstddef>
#include <string>

#include "tasks/task.hpp"

namespace tasks {

inline constexpr std::size_t kMaxTitle = 200;
inline constexpr std::size_t kMaxDescription = 2000;

struct ParsedPatch {
    TaskPatch patch;
    std::string error;  // vazio = ok
};

// Valida o corpo JSON de POST/PUT/PATCH e extrai os campos presentes.
// 'title' é aparado (trim) e deve ter 1..kMaxTitle caracteres.
ParsedPatch parse_patch(const crow::json::rvalue& body);

}  // namespace tasks
