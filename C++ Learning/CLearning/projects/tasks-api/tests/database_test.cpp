#include "tasks/database.hpp"

#include <gtest/gtest.h>

#include <filesystem>
#include <regex>
#include <string>

using tasks::Database;
using tasks::TaskPatch;

TEST(Database, CreateAssignsIdAndTimestamp) {
    Database db(":memory:");
    const auto task = db.create("Estudar Crow", "Fase 6");

    EXPECT_EQ(task.id, 1);
    EXPECT_EQ(task.title, "Estudar Crow");
    EXPECT_EQ(task.description, "Fase 6");
    EXPECT_FALSE(task.done);
    EXPECT_TRUE(
        std::regex_match(task.created_at, std::regex(R"(\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z)")))
        << task.created_at;
}

TEST(Database, GetReturnsNulloptForMissingId) {
    Database db(":memory:");
    EXPECT_FALSE(db.get(42).has_value());
}

TEST(Database, GetReturnsStoredTask) {
    Database db(":memory:");
    const auto created = db.create("A", "B", true);

    const auto fetched = db.get(created.id);
    ASSERT_TRUE(fetched.has_value());
    EXPECT_EQ(fetched->title, "A");
    EXPECT_TRUE(fetched->done);
}

TEST(Database, ListFiltersByDone) {
    Database db(":memory:");
    db.create("a", "", false);
    db.create("b", "", true);
    db.create("c", "", true);

    EXPECT_EQ(db.list(std::nullopt, 50, 0).size(), 3U);
    EXPECT_EQ(db.list(true, 50, 0).size(), 2U);
    EXPECT_EQ(db.list(false, 50, 0).size(), 1U);
}

TEST(Database, ListPaginates) {
    Database db(":memory:");
    for (int i = 1; i <= 5; ++i) {
        db.create("task " + std::to_string(i), "");
    }

    const auto page = db.list(std::nullopt, 2, 2);
    ASSERT_EQ(page.size(), 2U);
    EXPECT_EQ(page[0].title, "task 3");
    EXPECT_EQ(page[1].title, "task 4");
    EXPECT_TRUE(db.list(std::nullopt, 10, 5).empty());
}

TEST(Database, PatchUpdatesOnlyProvidedFields) {
    Database db(":memory:");
    const auto created = db.create("original", "descrição", false);

    TaskPatch patch;
    patch.done = true;
    const auto updated = db.update(created.id, patch);

    ASSERT_TRUE(updated.has_value());
    EXPECT_EQ(updated->title, "original");
    EXPECT_EQ(updated->description, "descrição");
    EXPECT_TRUE(updated->done);
    EXPECT_EQ(db.get(created.id)->done, true);
}

TEST(Database, UpdateOfMissingIdReturnsNullopt) {
    Database db(":memory:");
    TaskPatch patch;
    patch.title = "x";
    EXPECT_FALSE(db.update(7, patch).has_value());
}

TEST(Database, RemoveReportsWhetherARowWasDeleted) {
    Database db(":memory:");
    const auto created = db.create("a", "");

    EXPECT_TRUE(db.remove(created.id));
    EXPECT_FALSE(db.remove(created.id));
    EXPECT_FALSE(db.get(created.id).has_value());
}

TEST(Database, StoresSqlMetacharactersLiterally) {
    Database db(":memory:");
    const std::string nasty = "x'); DROP TABLE tasks;--";
    const auto created = db.create(nasty, "");

    EXPECT_EQ(db.get(created.id)->title, nasty);
    EXPECT_EQ(db.list(std::nullopt, 10, 0).size(), 1U);  // a tabela continua existindo
}

TEST(Database, PersistsAcrossConnections) {
    const auto path = std::filesystem::temp_directory_path() / "clearning_tasks_persist.db";
    std::filesystem::remove(path);
    {
        Database db(path.string());
        db.create("persistente", "");
    }
    {
        Database db(path.string());
        const auto tasks = db.list(std::nullopt, 10, 0);
        ASSERT_EQ(tasks.size(), 1U);
        EXPECT_EQ(tasks[0].title, "persistente");
    }
    for (const char* suffix : {"", "-wal", "-shm"}) {
        std::filesystem::remove(path.string() + suffix);
    }
}

TEST(Database, ThrowsWhenFileCannotBeOpened) {
    EXPECT_THROW(Database("/nonexistent-dir-clearning/tasks.db"), std::runtime_error);
}
