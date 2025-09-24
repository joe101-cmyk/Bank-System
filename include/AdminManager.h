#pragma once
#include <string>
#include "FileManager.h"
#include "Admin.h"
class AdminManager {
    FileManager fm;
public:
    static void printEmployeeMenu();
    Admin* login(int id, const std::string& adminFile);
    Admin* login(int id, const std::string& adminFile, const std::string& password);
    bool AdminOptions(Admin* admin, const std::string& employeeFile, const std::string& lastEmployeeFile);
};
