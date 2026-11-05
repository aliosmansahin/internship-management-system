#pragma once

#include <memory>
#include <string>

#include "User.h"
#include "Student.h"
#include "CommissionMember.h"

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
    Student *GetLoggedInStudent() { return dynamic_cast<Student *>(GetLoggedInUser()); }
    CommissionMember *GetLoggedInCommissionMember() { return dynamic_cast<CommissionMember *>(GetLoggedInUser()); }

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