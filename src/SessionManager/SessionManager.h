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

    SessionManager(const SessionManager&) = delete;
    SessionManager& operator=(const SessionManager&) = delete;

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
    SessionManager() : user(nullptr), loginStatus(LoginStatus::LOGGED_OUT) {}
    ~SessionManager() = default;

private:
    std::unique_ptr<User> user;
    LoginStatus loginStatus;
};