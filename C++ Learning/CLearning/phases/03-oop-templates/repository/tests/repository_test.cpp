#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

#include "repository/file_repository.hpp"
#include "repository/in_memory_repository.hpp"
#include "repository/person.hpp"

using repo::FileRepository;
using repo::InMemoryRepository;
using repo::Person;

TEST(Person, StreamRoundTrip) {
    const Person original(7, "Ana Maria");
    std::stringstream stream;
    stream << original;

    Person parsed;
    ASSERT_TRUE(stream >> parsed);
    EXPECT_EQ(parsed, original);
}

TEST(Person, RejectsMalformedInput) {
    std::istringstream stream("sem-formato");
    Person parsed;
    EXPECT_FALSE(stream >> parsed);
}

TEST(InMemoryRepository, SavesAndListsInInsertionOrder) {
    InMemoryRepository<Person> repository;
    repository.save({1, "Joao"});
    repository.save({2, "Maria"});

    const auto people = repository.list();
    ASSERT_EQ(people.size(), 2U);
    EXPECT_EQ(people[0].name(), "Joao");
    EXPECT_EQ(people[1].name(), "Maria");
}

TEST(InMemoryRepository, ClearRemovesEverything) {
    InMemoryRepository<Person> repository;
    repository.save({1, "Joao"});
    repository.clear();
    EXPECT_TRUE(repository.list().empty());
}

class FileRepositoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        path_ = std::filesystem::temp_directory_path() /
                (std::string("clearning_repo_") +
                 ::testing::UnitTest::GetInstance()->current_test_info()->name() + ".txt");
        std::filesystem::remove(path_);
    }
    void TearDown() override { std::filesystem::remove(path_); }

    std::filesystem::path path_;
};

TEST_F(FileRepositoryTest, MissingFileListsAsEmpty) {
    const FileRepository<Person> repository(path_.string());
    EXPECT_TRUE(repository.list().empty());
}

TEST_F(FileRepositoryTest, PersistsAndReloadsEntities) {
    {
        FileRepository<Person> writer(path_.string());
        writer.save({1, "Joao"});
        writer.save({2, "Maria Clara"});
    }

    const FileRepository<Person> reader(path_.string());
    const auto people = reader.list();
    ASSERT_EQ(people.size(), 2U);
    EXPECT_EQ(people[0], Person(1, "Joao"));
    EXPECT_EQ(people[1], Person(2, "Maria Clara"));
}

TEST_F(FileRepositoryTest, ClearTruncatesFile) {
    FileRepository<Person> repository(path_.string());
    repository.save({1, "Joao"});
    repository.clear();
    EXPECT_TRUE(repository.list().empty());
}

TEST_F(FileRepositoryTest, AcceptsWindowsLineEndings) {
    {
        std::ofstream out(path_, std::ios::binary);
        out << "1,Joao\r\n2,Maria\r\n";
    }
    const FileRepository<Person> repository(path_.string());
    const auto people = repository.list();
    ASSERT_EQ(people.size(), 2U);
    EXPECT_EQ(people[1].name(), "Maria");
}

TEST_F(FileRepositoryTest, CorruptedLineThrows) {
    {
        std::ofstream out(path_);
        out << "isto nao e uma pessoa\n";
    }
    const FileRepository<Person> repository(path_.string());
    EXPECT_THROW(repository.list(), std::runtime_error);
}

TEST(FileRepository, UnwritablePathThrowsOnSave) {
    FileRepository<Person> repository("/nonexistent-dir-clearning/people.txt");
    EXPECT_THROW(repository.save({1, "Joao"}), std::runtime_error);
}

TEST(Repository, WorksThroughBaseInterface) {
    std::unique_ptr<repo::Repository<Person>> repository =
        std::make_unique<InMemoryRepository<Person>>();
    repository->save({9, "Teste"});
    EXPECT_EQ(repository->list().size(), 1U);
}
