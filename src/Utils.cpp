#include <iostream>
#include <string>

using namespace std;

namespace Utils {

    int inputChecker(string &s, istream& in, ostream& out) {

        bool check;
        do {
            check = true;
            getline(in, s);
            if (s.empty()) {
                out << "Enter valid input " << endl;
                check = false;
                continue;
            }

            // Validate that each character is a digit
            for (size_t i = 0; i < s.length(); i++) {
                if (!(s[i] >= '0' && s[i] <= '9')) {
                    out << "Enter valid input " << endl;

                    check = false;
                    break;
                }
            }
        } while (!check);

        return std::stoi(s);
    }

    float inputCheckerFloat(string &s, istream& in, ostream& out) {

        bool check;
        int count = 0;
        do {
            check = true;
            getline(in, s);
            if (s.empty()) {
                out << "Enter valid input " << endl;
                check = false;
                continue;
            }

            // Validate that characters are digits or a single decimal point
            count = 0;
            for (size_t i = 0; i < s.length(); i++) {
                if (!(s[i] >= '0' && s[i] <= '9') && s[i] != '.') {
                    out << "Enter valid input " << endl;
                    check = false;
                    break;
                }
                if (s[i] == '.') {
                    count++;
                    if (count > 1) {
                        out << "Enter valid input " << endl;
                        check = false;
                        break;
                    }
                }
            }
        } while (!check);

        return stof(s);
    }
}
