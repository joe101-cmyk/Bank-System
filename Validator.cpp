#include "include/Validator.h"
#include <cctype>
using std::string;

bool Validator::isValidName(const string& n) {
    if (n.size() < 3 || n.size() > 20) return false;
    for (char c : n) if (!isalpha(c) && c != ' ') return false;
    return true;
}

bool Validator::isValidPassword(const string& pass) {
    if (pass.size() < 8 || pass.size() > 20) return false;
    for (char c : pass) if (c == ' ') return false;
    return true;
}
