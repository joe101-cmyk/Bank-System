#include "include/Client.h"
#include <iostream>
using std::string;
using std::cout;

Client::Client() : Person(), balance(0.0) {}
Client::Client(int i, const string& n, const string& p, double b) : Person(i, n, p), balance(b) {}
bool Client::setBalance(double b) { if (b >= 1500) { balance = b; return true; } return false; }
double Client::getBalance() const { return balance; }
void Client::deposit(double amount) { if (amount > 0) balance += amount; }
bool Client::withdraw(double amount) {
    if (amount > 0 && balance - amount >= 1500) { balance -= amount; return true; }
    return false;
}
bool Client::transferTo(double amount, Client& recipient) {
    if (amount > 0 && balance - amount >= 1500) {
        balance -= amount;
        recipient.deposit(amount);
        return true;
    }
    return false;
}
void Client::checkBalance() const { cout << "Balance: " << balance << "\n"; }
void Client::display() const {
    Person::display();
    cout << "Balance: " << balance << "\n";
}
