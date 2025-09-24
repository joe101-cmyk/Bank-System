#pragma once
#include <string>
#include "FileManager.h"
#include "Employee.h"
class EmployeeManager {
    FileManager fm;
public:
    static void printEmployeMenu();
    static void newClient(Employee* employee, const std::string& clientFile, const std::string& lastClientFile);
    static void listAllClients(Employee* employee, const std::string& clientFile);
    static void searchForClient(Employee* employee, const std::string& clientFile);
    static void editClientInfo(Employee* employee, const std::string& clientFile);
    Employee* login(int id, const std::string& password, const std::string& employeeFile);
    bool employeeOptions(Employee* employee, const std::string& clientFile, const std::string& lastClientFile);
};
