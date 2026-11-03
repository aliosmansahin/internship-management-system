#pragma once

#include <memory>
#include <string>

class User
{
}; // TODO: Remove after user class is created

class SessionManager
{
public:
    static SessionManager &GetInstance()
    {
        static SessionManager manager;
        return manager;
    }

public:
    User *GetLoggedInUser() { return user.get(); }

public:
    User *LoginAsStudent(int studentNumber);
    User *LoginAsCommissionMember(const std::string &userName, const std::string &password);
    void SignOut();

private:
    std::unique_ptr<User> user;
};