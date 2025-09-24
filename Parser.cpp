#include "include/Parser.h"
#include <sstream>
#include <vector>
using std::string;
using std::vector;

vector<string> Parser::split(const string& line) {
    vector<string> parts;
    std::stringstream ss(line);
    string token;
    while (getline(ss, token, '#')) parts.push_back(token);
    return parts;
}
Client Parser::parseToClient(const string& line) {
    vector<string> p = split(line);
    if (p.size() < 4) return Client();
    int id = stoi(p[0]);
    string name = p[1];
    string pass = p[2];
    double bal = stod(p[3]);
    return Client(id, name, pass, bal);
}
Employee Parser::parseToEmployee(const string& line) {
    vector<string> p = split(line);
    if (p.size() < 4) return Employee();
    int id = stoi(p[0]);
    string name = p[1];
    string pass = p[2];
    double sal = stod(p[3]);
    return Employee(id, name, pass, sal);
}
Admin Parser::parseToAdmin(const string& line) {
    vector<string> p = split(line);
    if (p.size() < 4) return Admin();
    int id = stoi(p[0]);
    string name = p[1];
    string pass = p[2];
    double sal = stod(p[3]);
    return Admin(id, name, pass, sal);
}
