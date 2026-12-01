#include "tasks/config.hpp"

#include <cstdlib>
#include <stdexcept>

#include "tasks/text_utils.hpp"

namespace tasks {

namespace {

std::string value_or(const EnvLookup& lookup, const char* name, const std::string& fallback) {
    const char* value = lookup(name);
    return (value && *value) ? std::string(value) : fallback;
}

}  // namespace

Config load_config(const EnvLookup& lookup) {
    Config config;
    config.db_path = value_or(lookup, "DB_PATH", config.db_path);
    config.host = value_or(lookup, "HOST", config.host);

    const char* raw_port = lookup("PORT");
    if (raw_port && *raw_port) {
        const auto port = parse_int(raw_port);
        if (!port || *port < 1 || *port > 65535) {
            throw std::invalid_argument(std::string("PORT inválida: '") + raw_port +
                                        "' (use um inteiro entre 1 e 65535)");
        }
        config.port = static_cast<std::uint16_t>(*port);
    }
    return config;
}

Config load_config() {
    return load_config([](const char* name) { return std::getenv(name); });
}

}  // namespace tasks
