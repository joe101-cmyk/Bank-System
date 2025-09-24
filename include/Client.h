#pragma once
#include "Person.h"
class Client : public Person {
    double balance;
public:
    Client();
    Client(int i, const std::string& n, const std::string& p, double b);
    bool setBalance(double b);
    double getBalance() const;
    void deposit(double amount);
    bool withdraw(double amount);
    bool transferTo(double amount, Client& recipient);
    void checkBalance() const;
    void display() const override;
};
