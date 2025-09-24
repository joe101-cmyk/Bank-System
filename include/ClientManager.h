#pragma once
#include <string>
#include "FileManager.h"
#include "Employee.h"
class ClientManager {
    FileManager fm;
public:
    static void printClientMenu();
    static void updatePassword(Person* person, const std::string& fileClients, int id);
    Client* login(int id, const std::string& password, const std::string& clientFile);
    bool clientOptions(Client* client, const std::string& clientFile);
};
