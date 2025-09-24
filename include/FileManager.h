#pragma once
#include <string>
#include <vector>
#include "DataSourceInterface.h"
class FileManager : public DataSourceInterface {
    std::string clientFile;
    std::string employeeFile;
    std::string adminFile;
public:
    FileManager();
    void addClient(const Client& obj) override;
    void addEmployee(const Employee& obj) override;
    void addAdmin(const Admin& obj) override;
    std::vector<Client> getAllClients() override;
    std::vector<Employee> getAllEmployees() override;
    std::vector<Admin> getAllAdmins() override;
    void removeAllClients() override;
    void removeAllEmployees() override;
    void removeAllAdmins() override;
    const std::string& getClientFileName() const;
    const std::string& getEmployeeFileName() const;
    const std::string& getAdminFileName() const;
};
