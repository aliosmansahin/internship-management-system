#pragma once

#include <string>

#include "Types.h"

struct InternshipResultData
{
    InternshipId internshipId;
    StudentId studentId;
    std::string firstName;
    std::string lastName;
    std::string firmName;
    unsigned int appliedDays;
    unsigned int calculatedDays;
    unsigned int actualDays;
    unsigned int acceptedDays;
};