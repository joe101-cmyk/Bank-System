#include "include/Person.h"
#include <iostream>
using std::string;
using std::cout;

Person::Person() : id(0), name(""), password("") {}
Person::Person(int i, const string& n, const string& p) : id(i), name(n), password(p) {}
void Person::setId(int i) { id = i; }
int Person::getId() const { return id; }
bool Person::setName(const string& n) { if (Validator::isValidName(n)) { name = n; return true; } return false; }
string Person::getName() const { return name; }
bool Person::setPassword(const string& p) { if (Validator::isValidPassword(p)) { password = p; return true; } return false; }
string Person::getPassword() const { return password; }
void Person::display() const {
    cout << "ID: " << id << "\n";
    cout << "Name: " << name << "\n";
}
Person::~Person() {}
