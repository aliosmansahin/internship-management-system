#pragma once

#include <memory>
#include <string>

class User
{
}; // TODO: Remove after user class is created

class Student : public User
{
};

class CommissionMember : public User
{
};

enum class LoginStatus
{
    STUDENT,
    COMMISSION_MEMBER,
    LOGGED_OUT
};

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
    // TODO: Casting get

public:
    bool HasLoggedIn() { return loginStatus != LoginStatus::LOGGED_OUT; }
    bool HasLoggedInAsStudent() { return loginStatus == LoginStatus::STUDENT; }
    bool HasLoggedInAsCommissionMember() { return loginStatus == LoginStatus::COMMISSION_MEMBER; }

public:
    User *LoginAsStudent(int studentNumber);
    User *LoginAsCommissionMember(const std::string &userName, const std::string &password);
    void SignOut();

private:
    std::unique_ptr<User> user;
    LoginStatus loginStatus = LoginStatus::LOGGED_OUT;
};