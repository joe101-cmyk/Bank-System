#include "include/Screens.h"
#include "include/ClientManager.h"
#include "include/EmployeeManager.h"
#include "include/AdminManager.h"
#include <iostream>
#include <limits>
using std::string;
using std::cout;
using std::cin;

void Screens::bankName() { cout << "====== SIMPLE BANK APP ======\n"; }
void Screens::welcome() { cout << "Welcome to the bank system\n"; }
void Screens::loginOptions() {
    cout << "1. Login as Client\n";
    cout << "2. Login as Employee\n";
    cout << "3. Login as Admin\n";
    cout << "0. Exit\n";
    cout << "Choose: ";
}
int Screens::loginAs() {
    int c; if (!(cin >> c)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return -1; }
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return c;
}
void Screens::invalid(int c) { cout << "Invalid option: " << c << "\n"; }
void Screens::logout() { cout << "Logged out.\n"; }
void Screens::loginScreen(int c, FileManager& fm) {
    if (c == 1) {
        cout << "Client Login - ID: "; int id; if (!(cin >> id)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; return; }
        cout << "Password: "; string p; cin.ignore(); getline(cin, p);
        ClientManager cm;
        Client* client = cm.login(id, p, fm.getClientFileName());
        if (!client) { cout << "Invalid credentials\n"; return; }
        cm.clientOptions(client, fm.getClientFileName());
    } else if (c == 2) {
        cout << "Employee Login - ID: "; int id; if (!(cin >> id)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; return; }
        cout << "Password: "; string p; cin.ignore(); getline(cin, p);
        EmployeeManager em;
        Employee* emp = em.login(id, p, fm.getEmployeeFileName());
        if (!emp) { cout << "Invalid credentials\n"; return; }
        em.employeeOptions(emp, fm.getClientFileName(), "lastClientId.txt");
    } else if (c == 3) {
        cout << "Admin Login - ID: "; int id; if (!(cin >> id)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; return; }
        cout << "Password: "; string p; cin.ignore(); getline(cin, p);
        AdminManager am;
        Admin* adm = am.login(id, fm.getAdminFileName(), p);
        if (!adm) { cout << "Invalid credentials\n"; return; }
        am.AdminOptions(adm, fm.getEmployeeFileName(), "lastEmployeeId.txt");
    } else cout << "Unknown role\n";
}
void Screens::runApp() {
    FileManager fm;
    bankName();
    welcome();
    while (true) {
        loginOptions();
        int choice = loginAs();
        if (choice == 0) { cout << "Exiting...\n"; break; }
        if (choice < 0) { cout << "Invalid input\n"; continue; }
        loginScreen(choice, fm);
    }
}
