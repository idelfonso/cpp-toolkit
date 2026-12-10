#include <gtest/gtest.h>

#include <ostream>
#include <string>
#include <string_view>
#include <vector>

#include "cpptoolkit/string_utils.hpp"

using cpptoolkit::join;
using cpptoolkit::split;
using cpptoolkit::trim;

using Strings = std::vector<std::string>;

// ---------------------------------------------------------------- trim

TEST(TrimTest, NoWhitespaceIsUnchanged) {
    EXPECT_EQ(trim("hello"), "hello");
}

TEST(TrimTest, RemovesLeadingWhitespace) {
    EXPECT_EQ(trim("   hello"), "hello");
}

TEST(TrimTest, RemovesTrailingWhitespace) {
    EXPECT_EQ(trim("hello   "), "hello");
}

TEST(TrimTest, RemovesWhitespaceOnBothSides) {
    EXPECT_EQ(trim("  hello  "), "hello");
}

TEST(TrimTest, WhitespaceOnlyBecomesEmpty) {
    EXPECT_TRUE(trim("   \t\n  ").empty());
}

TEST(TrimTest, EmptyInputStaysEmpty) {
    EXPECT_TRUE(trim("").empty());
}

TEST(TrimTest, KeepsInnerWhitespace) {
    EXPECT_EQ(trim("  a  b  "), "a  b");
}

TEST(TrimTest, HandlesTabsAndNewlines) {
    EXPECT_EQ(trim("\t\nhello\r\n"), "hello");
}

TEST(TrimTest, ResultViewsIntoTheInput) {
    const std::string input = "  hi  ";
    const std::string_view result = trim(input);
    EXPECT_EQ(result.data(), input.data() + 2);
    EXPECT_EQ(result.size(), 2U);
}

// Parameterized: a table of (input, expected) pairs.
struct TrimCase {
    std::string name;  // used as the test name suffix (alphanumeric only)
    std::string input;
    std::string expected;
};

// Lets GoogleTest print a TrimCase as its name instead of a raw byte dump.
void PrintTo(const TrimCase& trim_case, std::ostream* out) {
    *out << trim_case.name;
}

class TrimParamTest : public ::testing::TestWithParam<TrimCase> {};

TEST_P(TrimParamTest, TrimsAsExpected) {
    const auto& param = GetParam();
    EXPECT_EQ(trim(param.input), param.expected);
}

INSTANTIATE_TEST_SUITE_P(Cases, TrimParamTest,
                         ::testing::Values(TrimCase{"Empty", "", ""}, TrimCase{"Space", " ", ""},
                                           TrimCase{"Single", "a", "a"},
                                           TrimCase{"Padded", " a ", "a"},
                                           TrimCase{"MixedInner", "\t a b \n", "a b"}),
                         [](const ::testing::TestParamInfo<TrimCase>& info) {
                             return info.param.name;
                         });

// --------------------------------------------------------------- split

// Fixture: shared helper for building the expected result.
class SplitTest : public ::testing::Test {
protected:
    static Strings expected(Strings items) {
        return items;
    }
};

TEST_F(SplitTest, SplitsOnDelimiter) {
    EXPECT_EQ(split("a,b,c", ','), expected({"a", "b", "c"}));
}

TEST_F(SplitTest, EmptyInputGivesOneEmptyField) {
    EXPECT_EQ(split("", ','), expected({""}));
}

TEST_F(SplitTest, NoDelimiterGivesWholeString) {
    EXPECT_EQ(split("abc", ','), expected({"abc"}));
}

TEST_F(SplitTest, ConsecutiveDelimitersKeepEmptyFields) {
    EXPECT_EQ(split("a,,b", ','), expected({"a", "", "b"}));
}

TEST_F(SplitTest, LeadingAndTrailingDelimitersKeepEmptyFields) {
    EXPECT_EQ(split(",a,", ','), expected({"", "a", ""}));
}

// ---------------------------------------------------------------- join

TEST(JoinTest, JoinsWithSeparator) {
    EXPECT_EQ(join({"a", "b", "c"}, ", "), "a, b, c");
}

TEST(JoinTest, SingleElementHasNoSeparator) {
    EXPECT_EQ(join({"only"}, ", "), "only");
}

TEST(JoinTest, EmptyVectorGivesEmptyString) {
    EXPECT_EQ(join({}, ", "), "");
}

TEST(JoinTest, EmptySeparatorConcatenates) {
    EXPECT_EQ(join({"a", "b", "c"}, ""), "abc");
}

TEST(JoinTest, EmptyElementsAreKept) {
    EXPECT_EQ(join({"a", "", "b"}, "-"), "a--b");
}

// ----------------------------------------------------------- round trip

TEST(RoundTripTest, JoinOfSplitRestoresTheInput) {
    const std::string input = "a,,b,c,";
    EXPECT_EQ(join(split(input, ','), ","), input);
}
