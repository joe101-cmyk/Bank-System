#include "include/ClientManager.h"
#include "include/Employee.h"
#include "include/FilesHelper.h"
#include "include/Parser.h"
#include <iostream>
#include <limits>
#include <fstream>
using std::string;
using std::vector;
using std::cout;
using std::cin;

void ClientManager::printClientMenu() {
    cout << "\n--- Client Menu ---\n";
    cout << "1. Check Balance\n";
    cout << "2. Deposit\n";
    cout << "3. Withdraw\n";
    cout << "4. Transfer\n";
    cout << "5. Update Password\n";
    cout << "0. Logout\n";
    cout << "Choose: ";
}
void ClientManager::updatePassword(Person* person, const string& fileClients, int id) {
    cout << "Enter new password: ";
    string newp; getline(cin, newp);
    if (!Validator::isValidPassword(newp)) {
        cout << "Invalid password format.\n";
        return;
    }
    vector<string> lines;
    std::ifstream in(fileClients);
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> p = Parser::split(line);
        if (p.size() < 4) continue;
        int cid = stoi(p[0]);
        if (cid == id) {
            p[2] = newp;
            string newline = p[0] + "#" + p[1] + "#" + p[2] + "#" + p[3];
            lines.push_back(newline);
        } else {
            lines.push_back(line);
        }
    }
    in.close();
    FilesHelper::overwriteFileLines(fileClients, lines);
    cout << "Password updated.\n";
}
Client* ClientManager::login(int id, const string& password, const string& clientFile) {
    vector<Client> clients = FilesHelper::getClients(clientFile);
    for (auto& c : clients) {
        if (c.getId() == id && c.getPassword() == password) return new Client(c);
    }
    return nullptr;
}
bool ClientManager::clientOptions(Client* client, const string& clientFile) {
    if (!client) return false;
    while (true) {
        printClientMenu();
        int ch;
        if (!(cin >> ch)) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid input\n";
            continue;
        }
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (ch == 0) { cout << "Logout\n"; delete client; return true; }
        if (ch == 1) client->checkBalance();
        else if (ch == 2) {
            cout << "Amount to deposit: ";
            double a; if (!(cin >> a)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
            cin.ignore();
            client->deposit(a);
            Employee emp; emp.editClient(client->getId(), client->getName(), client->getPassword(), client->getBalance(), clientFile);
            cout << "Deposited.\n";
        }
        else if (ch == 3) {
            cout << "Amount to withdraw: ";
            double a; if (!(cin >> a)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
            cin.ignore();
            if (client->withdraw(a)) {
                Employee emp; emp.editClient(client->getId(), client->getName(), client->getPassword(), client->getBalance(), clientFile);
                cout << "Withdrawn.\n";
            } else cout << "Cannot withdraw (min balance constraint).\n";
        }
        else if (ch == 4) {
            cout << "Recipient ID: "; int rid; if (!(cin >> rid)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
            cout << "Amount: "; double amt; if (!(cin >> amt)) { cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); cout << "Invalid\n"; continue; }
            cin.ignore();
            Employee emp;
            Client* recipient = emp.searchClient(rid, clientFile);
            if (!recipient) { cout << "Recipient not found.\n"; continue; }
            if (client->transferTo(amt, *recipient)) {
                emp.editClient(client->getId(), client->getName(), client->getPassword(), client->getBalance(), clientFile);
                emp.editClient(recipient->getId(), recipient->getName(), recipient->getPassword(), recipient->getBalance(), clientFile);
                cout << "Transfer successful.\n";
            } else cout << "Transfer failed.\n";
            delete recipient;
        }
        else if (ch == 5) {
            updatePassword(client, clientFile, client->getId());
        }
        else cout << "Invalid option\n";
    }
    return false;
}
