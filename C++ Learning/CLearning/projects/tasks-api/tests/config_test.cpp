#include "tasks/config.hpp"

#include <gtest/gtest.h>

#include <map>
#include <stdexcept>
#include <string>

namespace {

tasks::Config load(const std::map<std::string, std::string>& env) {
    return tasks::load_config([&env](const char* name) -> const char* {
        const auto it = env.find(name);
        return it == env.end() ? nullptr : it->second.c_str();
    });
}

}  // namespace

TEST(Config, UsesDefaultsWhenEnvironmentIsEmpty) {
    const auto config = load({});
    EXPECT_EQ(config.db_path, "tasks.db");
    EXPECT_EQ(config.host, "0.0.0.0");
    EXPECT_EQ(config.port, 8080);
}

TEST(Config, ReadsAllVariables) {
    const auto config = load({{"DB_PATH", "/tmp/dev.db"}, {"HOST", "127.0.0.1"}, {"PORT", "3000"}});
    EXPECT_EQ(config.db_path, "/tmp/dev.db");
    EXPECT_EQ(config.host, "127.0.0.1");
    EXPECT_EQ(config.port, 3000);
}

TEST(Config, EmptyValuesFallBackToDefaults) {
    const auto config = load({{"DB_PATH", ""}, {"PORT", ""}});
    EXPECT_EQ(config.db_path, "tasks.db");
    EXPECT_EQ(config.port, 8080);
}

TEST(Config, RejectsInvalidPorts) {
    for (const char* bad : {"abc", "0", "-1", "65536", "80x", "99999999999"}) {
        EXPECT_THROW(load({{"PORT", bad}}), std::invalid_argument) << "PORT=" << bad;
    }
}

TEST(Config, AcceptsPortBoundaries) {
    EXPECT_EQ(load({{"PORT", "1"}}).port, 1);
    EXPECT_EQ(load({{"PORT", "65535"}}).port, 65535);
}
