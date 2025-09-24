#pragma once
#include <string>
class Validator {
public:
    static bool isValidName(const std::string& n);
    static bool isValidPassword(const std::string& pass);
};
