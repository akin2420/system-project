// Integration tests: they need a running PostgreSQL database.
// Connection settings come from DB_HOST, DB_PORT, DB_USER, DB_PASSWORD, DB_NAME.

#include <gtest/gtest.h>

#include "config.hpp"
#include "student_repository.hpp"

using sis::Student;
using sis::StudentRepository;

class RepositoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        repo = std::make_unique<StudentRepository>(sis::connectionStringFromEnv());
        repo->createSchema();
        // Clean up test IDs (90000+) from earlier runs.
        for (const Student& s : repo->list()) {
            if (s.id >= 90000) {
                repo->remove(s.id);
            }
        }
    }

    std::unique_ptr<StudentRepository> repo;
};

TEST_F(RepositoryTest, AddAndFind) {
    repo->add({90001, "Ali", "Yilmaz", "CSE", "test90001@school.edu"});

    auto found = repo->findById(90001);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, "Ali");
    EXPECT_EQ(found->email, "test90001@school.edu");
}

TEST_F(RepositoryTest, ListContainsAddedStudent) {
    repo->add({90002, "Ayse", "Demir", "EEE", "test90002@school.edu"});

    bool seen = false;
    for (const Student& s : repo->list()) {
        if (s.id == 90002) seen = true;
    }
    EXPECT_TRUE(seen);
}

TEST_F(RepositoryTest, UpdateChangesFields) {
    repo->add({90003, "Mehmet", "Kaya", "CSE", "test90003@school.edu"});
    repo->update({90003, "Mehmet", "Kaya", "ME", "new90003@school.edu"});

    auto found = repo->findById(90003);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->department, "ME");
    EXPECT_EQ(found->email, "new90003@school.edu");
}

TEST_F(RepositoryTest, DeleteRemovesStudent) {
    repo->add({90004, "Zeynep", "Arslan", "CSE", "test90004@school.edu"});
    repo->remove(90004);

    EXPECT_FALSE(repo->findById(90004).has_value());
}

TEST_F(RepositoryTest, DuplicateIdIsRejected) {
    repo->add({90005, "Can", "Ozturk", "CSE", "test90005@school.edu"});
    EXPECT_THROW(repo->add({90005, "Can", "Ozturk", "CSE", "other90005@school.edu"}),
                 sis::DuplicateError);
}

TEST_F(RepositoryTest, UpdateOrDeleteMissingStudentThrows) {
    EXPECT_THROW(repo->update({99999, "A", "B", "CSE", "x99999@school.edu"}), sis::NotFoundError);
    EXPECT_THROW(repo->remove(99999), sis::NotFoundError);
}

TEST_F(RepositoryTest, TransactionRollsBackOnError) {
    // The second student has the same ID as the first one,
    // so the whole transaction must be rolled back.
    std::vector<Student> batch = {
        {90006, "Elif", "Sahin", "CSE", "test90006@school.edu"},
        {90006, "Elif", "Sahin", "CSE", "dup90006@school.edu"},
    };
    EXPECT_THROW(repo->addMany(batch), sis::DuplicateError);

    // Rollback: the first insert must not be saved either.
    EXPECT_FALSE(repo->findById(90006).has_value());
}
