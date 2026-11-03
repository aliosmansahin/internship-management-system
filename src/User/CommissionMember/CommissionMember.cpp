#include "CommissionMember.h"

CommissionMember::CommissionMember(std::string firstName, std::string lastName, std::string commissionId)
    : User(firstName, lastName)
{
    this->commissionId = commissionId;
}