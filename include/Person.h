#pragma once
#include <string>
#include "Validator.h"
class Person {
protected:
    int id;
    std::string name;
    std::string password;
public:
    Person();
    Person(int i, const std::string& n, const std::string& p);
    void setId(int i);
    int getId() const;
    bool setName(const std::string& n);
    std::string getName() const;
    bool setPassword(const std::string& p);
    std::string getPassword() const;
    virtual void display() const;
    virtual ~Person();
};
