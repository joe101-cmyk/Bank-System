#include "include/FileManager.h"
#include "include/FilesHelper.h"
FileManager::FileManager() : clientFile("Clients.txt"), employeeFile("Employees.txt"), adminFile("Admins.txt") {}
void FileManager::addClient(const Client& obj) { FilesHelper::saveClient(obj, clientFile); }
void FileManager::addEmployee(const Employee& obj) { FilesHelper::saveEmployee(obj, employeeFile); }
void FileManager::addAdmin(const Admin& obj) { FilesHelper::saveEmployee(obj, adminFile); }
std::vector<Client> FileManager::getAllClients() { return FilesHelper::getClients(clientFile); }
std::vector<Employee> FileManager::getAllEmployees() { return FilesHelper::getEmployees(employeeFile); }
std::vector<Admin> FileManager::getAllAdmins() { return FilesHelper::getAdmins(adminFile); }
void FileManager::removeAllClients() { FilesHelper::clearFile(clientFile); }
void FileManager::removeAllEmployees() { FilesHelper::clearFile(employeeFile); }
void FileManager::removeAllAdmins() { FilesHelper::clearFile(adminFile); }
const std::string& FileManager::getClientFileName() const { return clientFile; }
const std::string& FileManager::getEmployeeFileName() const { return employeeFile; }
const std::string& FileManager::getAdminFileName() const { return adminFile; }
