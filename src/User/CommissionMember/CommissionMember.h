#pragma once

#include "User.h"

class CommissionMember : public User
{
public:
    CommissionMember() = delete;
    CommissionMember(std::string firstName, std::string lastName, std::string commissionId);
    ~CommissionMember() = default;

private:
    std::string commissionId;
};