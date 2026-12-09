#pragma once

#include <string>

#include "Date.h"

struct InternshipApplicationInputData
{
    std::string firmName;
    std::string firmAddress;
    std::string serviceField;
    unsigned long long phoneNumber;
    std::string email;
    std::string website;
    std::string authorizedPersonFullname;
    std::string authorizedPersonDuty;
    std::string authorizedPersonEmail;
    std::string authorizedPersonTitle;
    bool rdActivityStatus;
    bool saturdayWorkStatus;
    Date internshipStart;
    Date internshipEnd;
    int requestedDays;
};