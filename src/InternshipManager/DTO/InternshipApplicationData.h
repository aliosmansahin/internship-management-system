#pragma once

#include <string>

#include "Date.h"
#include "PhoneNumber.h"

#include "DataGetter/DTO.h"

enum class InternshipApplicationStatus; // Forward declaration for status

struct InternshipApplicationData
{
    /* Managed by internship manager */
    InternshipId id;
    InternshipApplicationStatus status;
    StudentId studentId;

    /* Got from the student */
    std::string firmName;
    std::string firmAddress;
    std::string serviceField;
    PhoneNumber phoneNumber;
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

    StudentData studentData; /* This field is not filled by the InternshipApplication::GetData()
        but InternshipManager loads the studentData from the given student id and assigns it into this object.
    */
};