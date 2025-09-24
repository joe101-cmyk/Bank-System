#include "include/FilesHelper.h"
#include "include/Parser.h"
#include <fstream>
using std::string;
using std::vector;

void FilesHelper::saveLast(const string& fileName, int id) {
    std::ofstream out(fileName, std::ios::trunc);
    if (out) out << id;
}
int FilesHelper::getLast(const string& fileName) {
    std::ifstream in(fileName);
    int x = 0;
    if (in && (in >> x)) return x;
    return 0;
}
void FilesHelper::saveClient(const Client& c, const string& clientFile) {
    std::ofstream out(clientFile, std::ios::app);
    if (out) out << c.getId() << "#" << c.getName() << "#" << c.getPassword() << "#" << c.getBalance() << "\n";
}
void FilesHelper::saveEmployee(const Employee& e, const string& employeeFile) {
    std::ofstream out(employeeFile, std::ios::app);
    if (out) out << e.getId() << "#" << e.getName() << "#" << e.getPassword() << "#" << e.getSalary() << "\n";
}
vector<Client> FilesHelper::getClients(const string& clientFile) {
    vector<Client> outv;
    std::ifstream in(clientFile);
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Client c = Parser::parseToClient(line);
        if (c.getId() != 0) outv.push_back(c);
    }
    return outv;
}
vector<Employee> FilesHelper::getEmployees(const string& employeeFile) {
    vector<Employee> outv;
    std::ifstream in(employeeFile);
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Employee e = Parser::parseToEmployee(line);
        if (e.getId() != 0) outv.push_back(e);
    }
    return outv;
}
vector<Admin> FilesHelper::getAdmins(const string& adminFile) {
    vector<Admin> outv;
    std::ifstream in(adminFile);
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Admin a = Parser::parseToAdmin(line);
        if (a.getId() != 0) outv.push_back(a);
    }
    return outv;
}
void FilesHelper::clearFile(const string& filename) {
    std::ofstream out(filename, std::ios::trunc);
}
void FilesHelper::overwriteFileLines(const string& filename, const vector<string>& lines) {
    std::ofstream out(filename, std::ios::trunc);
    if (!out) return;
    for (const auto& l : lines) out << l << "\n";
}
