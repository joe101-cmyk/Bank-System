#include "include/AdminManager.h"
#include "include/FilesHelper.h"
#include <iostream>
#include <limits>
using std::string;
using std::vector;
using std::cout;
using std::cin;

void AdminManager::printEmployeeMenu() {
    cout << "\n--- Admin Menu ---\n";
    cout << "1. Add Employee\n";
    cout << "2. List Employees\n";
    cout << "3. Search Employee\n";
    cout << "4. Edit Employee\n";
    cout << "0. Logout\n";
    cout << "Choose: ";
}
Admin* AdminManager::login(int id, const string& adminFile) {
    vector<Admin> admins = FilesHelper::getAdmins(adminFile);
    for (auto& a : admins) if (a.getId() == id && a.getPassword() == a.getPassword()) return new Admin(a);
    for (auto& a : admins) if (a.getId() == id && a.getPassword() == a.getPassword()) return new Admin(a);
    return nullptr;
}
Admin* AdminManager::login(int id, const string& adminFile, const string& password) {
    vector<Admin> admins = FilesHelper::getAdmins(adminFile);
    for (auto& a : admins) if (a.getId() == id && a.getPassword() == password) return new Admin(a);
    return nullptr;
}
bool AdminManager::AdminOptions(Admin* admin, const string& employeeFile, const string& lastEmployeeFile) {
    if (!admin) return false;
    while (true) {
        printEmployeeMenu();
        int ch; if (!(cin >> ch)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
        cin.ignore();
        if (ch == 0) { cout << "Logout\n"; delete admin; return true; }
        if (ch == 1) {
            int id = FilesHelper::getLast(lastEmployeeFile) + 1;
            cout << "New Employee ID: " << id << "\n";
            string name, pass; double sal;
            cout << "Name: "; getline(cin, name);
            if (!Validator::isValidName(name)) { cout << "Invalid name\n"; continue; }
            cout << "Password: "; getline(cin, pass);
            if (!Validator::isValidPassword(pass)) { cout << "Invalid pass\n"; continue; }
            cout << "Salary (>=5000): "; if (!(cin >> sal)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
            cin.ignore();
            if (sal < 5000) { cout << "Salary too small\n"; continue; }
            Employee e(id, name, pass, sal);
            admin->addEmployee(e, employeeFile);
            FilesHelper::saveLast(lastEmployeeFile, id);
            cout << "Employee added\n";
        }
        else if (ch == 2) {
            vector<Employee> v = admin->listEmployees(employeeFile);
            if (v.empty()) cout << "No employees\n";
            else for (auto& e : v) e.display();
        }
        else if (ch == 3) {
            cout << "Enter employee ID: "; int id; if (!(cin >> id)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
            cin.ignore();
            Employee* e = admin->searchEmployee(id, employeeFile);
            if (!e) cout << "Not found\n"; else { e->display(); delete e; }
        }
        else if (ch == 4) {
            cout << "Enter employee ID: "; int id; if (!(cin >> id)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
            cin.ignore();
            cout << "New name: "; string name; getline(cin, name);
            cout << "New password: "; string pass; getline(cin, pass);
            cout << "New salary: "; double sal; if (!(cin >> sal)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
            cin.ignore();
            if (!admin->editEmployee(id, name, pass, sal, employeeFile)) cout << "Edit failed\n"; else cout << "Edited\n";
        }
        else cout << "Invalid\n";
    }
    return false;
}
