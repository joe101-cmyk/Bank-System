#include "include/Employee.h"
#include "include/FilesHelper.h"
#include "include/Parser.h"
#include <fstream>
#include <vector>
#include <iostream>
using std::string;
using std::vector;

Employee::Employee() : Person(), salary(0.0) {}
Employee::Employee(int i, const string& n, const string& p, double s) : Person(i, n, p), salary(s) {}
bool Employee::setSalary(double s) { if (s >= 5000) { salary = s; return true; } return false; }
double Employee::getSalary() const { return salary; }
void Employee::display() const {
    Person::display();
    std::cout << "Salary: " << salary << "\n";
}
bool Employee::addClient(const Client& client, const string& clientFile) {
    FilesHelper::saveClient(client, clientFile);
    return true;
}
Client* Employee::searchClient(int id, const string& clientFile) {
    vector<Client> clients = FilesHelper::getClients(clientFile);
    for (auto& c : clients) if (c.getId() == id) return new Client(c);
    return nullptr;
}
vector<Client> Employee::listClients(const string& clientFile) {
    return FilesHelper::getClients(clientFile);
}
bool Employee::editClient(int id, const string& name, const string& password, double balance, const string& clientFile) {
    std::ifstream in(clientFile);
    if (!in) return false;
    vector<string> lines;
    string line;
    bool found = false;
    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> p = Parser::split(line);
        if (p.size() < 4) continue;
        int cid = stoi(p[0]);
        if (cid == id) {
            Client temp;
            temp.setId(id);
            if (!temp.setName(name)) return false;
            if (!temp.setPassword(password)) return false;
            if (!temp.setBalance(balance)) return false;
            string newline = std::to_string(temp.getId()) + "#" + temp.getName() + "#" + temp.getPassword() + "#" + std::to_string(temp.getBalance());
            lines.push_back(newline);
            found = true;
        } else {
            lines.push_back(line);
        }
    }
    in.close();
    if (!found) return false;
    FilesHelper::overwriteFileLines(clientFile, lines);
    return true;
}
