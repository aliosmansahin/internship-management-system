#pragma once

#include <string>

#include "Types.h"

#include "FileHandler.h"

class InternshipResult
{
private:
    InternshipResult() = delete;
    InternshipResult(InternshipId internshipId,
                     StudentId studentId,
                     const std::string &firstName,
                     const std::string &lastName,
                     const std::string &firmName,
                     unsigned int appliedDays,
                     unsigned int calculatedDays,
                     unsigned int actualDays,
                     unsigned int acceptedDays);

    InternshipResult(FileHandler &handler);

private:
    // TODO: GetData method

public:
    InternshipId GetInternshipId() { return internshipId; }

    friend class InternshipManager;

private:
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