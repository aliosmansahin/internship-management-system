#pragma once

#include <string>

#include "Types.h"

#include "FileHandler.h"

#include "InternshipResultData.h"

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
    void SaveDataToFile(FileHandler& handler) const;

private:
    InternshipResultData GetData() const
    {
        return InternshipResultData{internshipId, studentId, firstName,
                                    lastName, firmName, appliedDays,
                                    calculatedDays, actualDays, acceptedDays};
    }

public:
    InternshipId GetInternshipId() const { return internshipId; }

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