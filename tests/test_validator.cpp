#include <gtest/gtest.h>

#include "validator.hpp"

using sis::ValidationError;

TEST(ValidatorTest, ParsesValidId) {
    EXPECT_EQ(sis::parseId("1001"), 1001);
}

TEST(ValidatorTest, RejectsNonNumericId) {
    EXPECT_THROW(sis::parseId("abc"), ValidationError);
    EXPECT_THROW(sis::parseId("-5"), ValidationError);
    EXPECT_THROW(sis::parseId(""), ValidationError);
}

TEST(ValidatorTest, RejectsZeroAndTooLargeId) {
    EXPECT_THROW(sis::parseId("0"), ValidationError);
    EXPECT_THROW(sis::parseId("12345678901"), ValidationError);
}

TEST(ValidatorTest, AcceptsValidEmail) {
    EXPECT_NO_THROW(sis::validateEmail("ali@school.edu"));
    EXPECT_NO_THROW(sis::validateEmail("ali.yilmaz@school.edu.tr"));
}

TEST(ValidatorTest, RejectsInvalidEmail) {
    EXPECT_THROW(sis::validateEmail("ali"), ValidationError);
    EXPECT_THROW(sis::validateEmail("ali@school"), ValidationError);
    EXPECT_THROW(sis::validateEmail("@school.edu"), ValidationError);
}

TEST(ValidatorTest, RejectsEmptyOrNumericName) {
    EXPECT_THROW(sis::validateName("Name", ""), ValidationError);
    EXPECT_THROW(sis::validateName("Name", "Ali2"), ValidationError);
    EXPECT_NO_THROW(sis::validateName("Name", "Ali"));
}

TEST(ValidatorTest, ValidatesWholeStudent) {
    sis::Student s{1001, "Ali", "Yilmaz", "CSE", "ali@school.edu"};
    EXPECT_NO_THROW(sis::validateStudent(s));

    s.department = "";
    EXPECT_THROW(sis::validateStudent(s), ValidationError);
}
