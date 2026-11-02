#pragma once

#include <memory>
#include <string>

class User; // TODO: Remove after user class is created

class SessionManager
{
public:
    static SessionManager &GetInstance()
    {
        static SessionManager manager;
        return manager;
    }

public:
    std::shared_ptr<User> GetLoggedInUser() { return user; }

public:
    std::shared_ptr<User> LoginAsStudent(int studentNumber);
    std::shared_ptr<User> LoginAsCommissionMember(const std::string &userName, const std::string &password);
    // TODO: Sign Out Logic

private:
    std::shared_ptr<User> user;
};