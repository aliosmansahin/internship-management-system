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
    const User *GetLoggedInUser() const { return user.get(); }
    const Student *GetLoggedInStudent() const { return dynamic_cast<const Student *>(GetLoggedInUser()); }
    const CommissionMember *GetLoggedInCommissionMember() const { return dynamic_cast<const CommissionMember *>(GetLoggedInUser()); }

public:
    bool HasLoggedIn() const { return loginStatus != LoginStatus::LOGGED_OUT; }
    bool HasLoggedInAsStudent() const { return loginStatus == LoginStatus::STUDENT; }
    bool HasLoggedInAsCommissionMember() const { return loginStatus == LoginStatus::COMMISSION_MEMBER; }

public:
    const User *LoginAsStudent(int studentNumber);
    const User *LoginAsCommissionMember(const std::string &userName, const std::string &password);
    void SignOut();

private:
    std::unique_ptr<User> user;
    LoginStatus loginStatus = LoginStatus::LOGGED_OUT;
};