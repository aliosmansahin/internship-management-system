#pragma once

#include <string>

#include "Date.h"

enum class InternshipApplicationStatus; // Forward declaration for status

struct InternshipApplicationData
{
    /* Managed by internship manager */
    unsigned long long id;
    InternshipApplicationStatus status;
    int studentId;

    /* Got from the student */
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
    Date applicationDate;
    Date internshipStart;
    Date internshipEnd;
    int requestedDays;
    int calculatedWorkDays;
    std::string rejectionReason;
};