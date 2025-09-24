#pragma once
#include <string>
#include <vector>
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
class FilesHelper {
public:
    static void saveLast(const std::string& fileName, int id);
    static int getLast(const std::string& fileName);
    static void saveClient(const Client& c, const std::string& clientFile);
    static void saveEmployee(const Employee& e, const std::string& employeeFile);
    static std::vector<Client> getClients(const std::string& clientFile);
    static std::vector<Employee> getEmployees(const std::string& employeeFile);
    static std::vector<Admin> getAdmins(const std::string& adminFile);
    static void clearFile(const std::string& filename);
    static void overwriteFileLines(const std::string& filename, const std::vector<std::string>& lines);
};
