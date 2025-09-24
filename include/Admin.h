#pragma once
#include "Employee.h"
#include <vector>
class Admin : public Employee {
public:
    Admin();
    Admin(int i, const std::string& n, const std::string& p, double s);
    void display() const override;
    bool addClient(const Client& client, const std::string& clientFile);
    Client* searchClient(int id, const std::string& clientFile);
    std::vector<Client> listClients(const std::string& clientFile);
    bool editClient(int id, const std::string& name, const std::string& password, double balance, const std::string& clientFile);
    bool addEmployee(const Employee& employee, const std::string& employeeFile);
    Employee* searchEmployee(int id, const std::string& employeeFile);
    bool editEmployee(int id, const std::string& name, const std::string& password, double salary, const std::string& employeeFile);
    std::vector<Employee> listEmployees(const std::string& employeeFile);
};
