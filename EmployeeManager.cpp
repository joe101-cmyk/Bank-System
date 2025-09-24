#include "include/EmployeeManager.h"
#include "include/FilesHelper.h"
#include "include/Parser.h"
#include <iostream>
#include <limits>
using std::string;
using std::vector;
using std::cout;
using std::cin;

void EmployeeManager::printEmployeMenu() {
    cout << "\n--- Employee Menu ---\n";
    cout << "1. Add New Client\n";
    cout << "2. List All Clients\n";
    cout << "3. Search For Client\n";
    cout << "4. Edit Client Info\n";
    cout << "0. Logout\n";
    cout << "Choose: ";
}
void EmployeeManager::newClient(Employee* employee, const string& clientFile, const string& lastClientFile) {
    int id = FilesHelper::getLast(lastClientFile) + 1;
    cout << "New Client ID: " << id << "\n";
    string name, pass; double bal;
    cout << "Name: "; getline(cin, name);
    if (!Validator::isValidName(name)) { cout << "Invalid name\n"; return; }
    cout << "Password: "; getline(cin, pass);
    if (!Validator::isValidPassword(pass)) { cout << "Invalid pass\n"; return; }
    cout << "Initial balance (>=1500): "; if (!(cin >> bal)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; return; }
    cin.ignore();
    if (bal < 1500) { cout << "Balance must be >=1500\n"; return; }
    Client c(id, name, pass, bal);
    employee->addClient(c, clientFile);
    FilesHelper::saveLast(lastClientFile, id);
    cout << "Client added.\n";
}
void EmployeeManager::listAllClients(Employee* employee, const string& clientFile) {
    vector<Client> v = employee->listClients(clientFile);
    if (v.empty()) { cout << "No clients.\n"; return; }
    for (auto& c : v) c.display();
}
void EmployeeManager::searchForClient(Employee* employee, const string& clientFile) {
    cout << "Enter client ID: ";
    int id; if (!(cin >> id)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; return; }
    cin.ignore();
    Client* c = employee->searchClient(id, clientFile);
    if (!c) cout << "Not found\n";
    else { c->display(); delete c; }
}
void EmployeeManager::editClientInfo(Employee* employee, const string& clientFile) {
    cout << "Enter client ID: ";
    int id; if (!(cin >> id)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; return; }
    cin.ignore();
    cout << "New name: "; string name; getline(cin, name);
    cout << "New password: "; string pass; getline(cin, pass);
    cout << "New balance: "; double bal; if (!(cin >> bal)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; return; }
    cin.ignore();
    if (!employee->editClient(id, name, pass, bal, clientFile)) cout << "Edit failed\n"; else cout << "Edited\n";
}
Employee* EmployeeManager::login(int id, const string& password, const string& employeeFile) {
    vector<Employee> emps = FilesHelper::getEmployees(employeeFile);
    for (auto& e : emps) if (e.getId() == id && e.getPassword() == password) return new Employee(e);
    return nullptr;
}
bool EmployeeManager::employeeOptions(Employee* employee, const string& clientFile, const string& lastClientFile) {
    if (!employee) return false;
    while (true) {
        printEmployeMenu();
        int ch; if (!(cin >> ch)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
        cin.ignore();
        if (ch == 0) { cout << "Logout\n"; delete employee; return true; }
        if (ch == 1) newClient(employee, clientFile, lastClientFile);
        else if (ch == 2) listAllClients(employee, clientFile);
        else if (ch == 3) searchForClient(employee, clientFile);
        else if (ch == 4) editClientInfo(employee, clientFile);
        else cout << "Invalid\n";
    }
    return false;
}
