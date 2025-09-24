#include "include/Admin.h"
#include "include/FilesHelper.h"
#include "include/Parser.h"
#include <vector>
#include <fstream>
#include <iostream>
using std::string;
using std::vector;

Admin::Admin() : Employee() {}
Admin::Admin(int i, const string& n, const string& p, double s) : Employee(i, n, p, s) {}
void Admin::display() const {
    std::cout << "[ADMIN]\n";
    Employee::display();
}
bool Admin::addClient(const Client& client, const string& clientFile) { return Employee::addClient(client, clientFile); }
Client* Admin::searchClient(int id, const string& clientFile) { return Employee::searchClient(id, clientFile); }
vector<Client> Admin::listClients(const string& clientFile) { return Employee::listClients(clientFile); }
bool Admin::editClient(int id, const string& name, const string& password, double balance, const string& clientFile) { return Employee::editClient(id, name, password, balance, clientFile); }
bool Admin::addEmployee(const Employee& employee, const string& employeeFile) {
    FilesHelper::saveEmployee(employee, employeeFile);
    return true;
}
Employee* Admin::searchEmployee(int id, const string& employeeFile) {
    vector<Employee> emps = FilesHelper::getEmployees(employeeFile);
    for (auto& e : emps) if (e.getId() == id) return new Employee(e);
    return nullptr;
}
bool Admin::editEmployee(int id, const string& name, const string& password, double salary, const string& employeeFile) {
    std::ifstream in(employeeFile);
    if (!in) return false;
    vector<string> lines;
    string line;
    bool found = false;
    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> p = Parser::split(line);
        if (p.size() < 4) continue;
        int eid = stoi(p[0]);
        if (eid == id) {
            Employee temp;
            temp.setId(id);
            if (!temp.setName(name)) return false;
            if (!temp.setPassword(password)) return false;
            if (!temp.setSalary(salary)) return false;
            string newline = std::to_string(temp.getId()) + "#" + temp.getName() + "#" + temp.getPassword() + "#" + std::to_string(temp.getSalary());
            lines.push_back(newline);
            found = true;
        } else {
            lines.push_back(line);
        }
    }
    in.close();
    if (!found) return false;
    FilesHelper::overwriteFileLines(employeeFile, lines);
    return true;
}
vector<Employee> Admin::listEmployees(const string& employeeFile) {
    return FilesHelper::getEmployees(employeeFile);
}
