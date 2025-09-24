#pragma once
#include "Person.h"
#include <vector>
#include <string>
class Client;
class Employee : public Person {
protected:
    double salary;
public:
    Employee();
    Employee(int i, const std::string& n, const std::string& p, double s);
    bool setSalary(double s);
    double getSalary() const;
    void display() const override;
    bool addClient(const Client& client, const std::string& clientFile);
    Client* searchClient(int id, const std::string& clientFile);
    std::vector<Client> listClients(const std::string& clientFile);
    bool editClient(int id, const std::string& name, const std::string& password, double balance, const std::string& clientFile);
};
