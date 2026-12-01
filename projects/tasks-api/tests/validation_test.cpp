#include "tasks/validation.hpp"

#include <gtest/gtest.h>

#include <string>

#include "tasks/text_utils.hpp"

using tasks::parse_int;
using tasks::parse_patch;

namespace {

tasks::ParsedPatch parse(const std::string& json) {
    const auto body = crow::json::load(json);
    return parse_patch(body);
}

}  // namespace

TEST(ParsePatch, AcceptsAllFields) {
    const auto result = parse(R"({"title":"  Estudar  ","description":"d","done":true})");
    EXPECT_TRUE(result.error.empty());
    EXPECT_EQ(result.patch.title, "Estudar");  // trim aplicado
    EXPECT_EQ(result.patch.description, "d");
    EXPECT_EQ(result.patch.done, true);
}

TEST(ParsePatch, EmptyObjectIsValidAndEmpty) {
    const auto result = parse("{}");
    EXPECT_TRUE(result.error.empty());
    EXPECT_FALSE(result.patch.title.has_value());
    EXPECT_FALSE(result.patch.description.has_value());
    EXPECT_FALSE(result.patch.done.has_value());
}

TEST(ParsePatch, RejectsNonObjectBody) { EXPECT_FALSE(parse("[1,2]").error.empty()); }

TEST(ParsePatch, RejectsWrongTypes) {
    EXPECT_FALSE(parse(R"({"title":1})").error.empty());
    EXPECT_FALSE(parse(R"({"description":false})").error.empty());
    EXPECT_FALSE(parse(R"({"done":"yes"})").error.empty());
}

TEST(ParsePatch, RejectsBlankOrTooLongTitle) {
    EXPECT_FALSE(parse(R"({"title":"   "})").error.empty());
    const std::string long_title(tasks::kMaxTitle + 1, 'a');
    EXPECT_FALSE(parse(R"({"title":")" + long_title + R"("})").error.empty());
    const std::string max_title(tasks::kMaxTitle, 'a');
    EXPECT_TRUE(parse(R"({"title":")" + max_title + R"("})").error.empty());
}

TEST(ParsePatch, RejectsTooLongDescription) {
    const std::string long_description(tasks::kMaxDescription + 1, 'a');
    EXPECT_FALSE(parse(R"({"description":")" + long_description + R"("})").error.empty());
}

TEST(TextUtils, ParseIntAcceptsOnlyWholeIntegers) {
    EXPECT_EQ(parse_int("42"), 42);
    EXPECT_EQ(parse_int("-3"), -3);
    EXPECT_FALSE(parse_int("").has_value());
    EXPECT_FALSE(parse_int("12abc").has_value());
    EXPECT_FALSE(parse_int("abc").has_value());
    EXPECT_FALSE(parse_int("99999999999").has_value());
}

TEST(TextUtils, TrimRemovesSurroundingWhitespace) {
    EXPECT_EQ(tasks::trim("  \t a b \n"), "a b");
    EXPECT_EQ(tasks::trim("   "), "");
}
