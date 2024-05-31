#include <gtest/gtest.h>
#include "Utils.h"
#include <sstream>

TEST(UtilsTest, InputCheckerValidInt) {
    std::string input = "123\n";
    std::istringstream in(input);
    std::ostringstream out;
    std::string s;
    
    int result = Utils::inputChecker(s, in, out);
    EXPECT_EQ(result, 123);
}

TEST(UtilsTest, InputCheckerInvalidThenValid) {
    std::string input = "abc\n456\n";
    std::istringstream in(input);
    std::ostringstream out;
    std::string s;
    
    int result = Utils::inputChecker(s, in, out);
    EXPECT_EQ(result, 456);
    EXPECT_NE(out.str().find("Enter valid input"), std::string::npos);
}

TEST(UtilsTest, InputCheckerFloat) {
    std::string input = "12.34\n";
    std::istringstream in(input);
    std::ostringstream out;
    std::string s;
    
    float result = Utils::inputCheckerFloat(s, in, out);
    EXPECT_FLOAT_EQ(result, 12.34f);
}
