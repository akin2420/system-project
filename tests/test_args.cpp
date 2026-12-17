#include <gtest/gtest.h>

#include "args.hpp"
#include "validator.hpp"

using sis::ValidationError;

TEST(ArgsTest, ParsesOptions) {
    auto options = sis::parseOptions({"--id", "1001", "--name", "Ali"}, {"id", "name"});
    EXPECT_EQ(options["id"], "1001");
    EXPECT_EQ(options["name"], "Ali");
    EXPECT_EQ(options.size(), 2u);
}

TEST(ArgsTest, RejectsUnknownOption) {
    EXPECT_THROW(sis::parseOptions({"--age", "20"}, {"id"}), ValidationError);
}

TEST(ArgsTest, RejectsMissingValue) {
    EXPECT_THROW(sis::parseOptions({"--id"}, {"id"}), ValidationError);
}

TEST(ArgsTest, RejectsDuplicateOption) {
    EXPECT_THROW(sis::parseOptions({"--id", "1", "--id", "2"}, {"id"}), ValidationError);
}

TEST(ArgsTest, RejectsValueWithoutFlag) {
    EXPECT_THROW(sis::parseOptions({"1001"}, {"id"}), ValidationError);
}
