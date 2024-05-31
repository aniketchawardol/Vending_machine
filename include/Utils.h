#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <iostream>

namespace Utils {
    // Converts user input into an integer after validating it as a numeric string.
    // Converts user input into an integer after validating it as a numeric string.
    int inputChecker(std::string &s, std::istream& in = std::cin, std::ostream& out = std::cout);


    // Converts user input into a float.
    float inputCheckerFloat(std::string &s, std::istream& in = std::cin, std::ostream& out = std::cout);
}

#endif // UTILS_H
