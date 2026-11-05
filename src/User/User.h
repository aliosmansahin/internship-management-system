#pragma once

#include <string>

class User
{
public:
    User() = delete;
    User(std::string firstName, std::string lastName);
    virtual ~User() = default;

protected:
    std::string firstName;
    std::string lastName;
};