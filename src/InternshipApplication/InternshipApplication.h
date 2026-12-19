#pragma once

#include <string>

#include "Date.h"
#include "PhoneNumber.h"

#include "FileHandler.h"

#include "InternshipApplicationData.h"

#include "Types.h"

#include "ApplicationStatus.h"

class InternshipApplication
{
private:
    InternshipApplication() = delete;
    InternshipApplication(
        InternshipId id,
        StudentId studentId,
        const std::string &firmName,
        const std::string &firmAddress,
        const std::string &serviceField,
        const PhoneNumber &phoneNumber,
        const std::string &email,
        const std::string &website,
        const std::string &authorizedPersonFullname,
        const std::string &authorizedPersonDuty,
        const std::string &authorizedPersonEmail,
        const std::string &authorizedPersonTitle,
        bool rdActivityStatus,
        bool saturdayWorkStatus,
        const Date &applicationDate,
        const Date &internshipStart,
        const Date &internshipEnd,
        int requestedDays,
        int calculatedWorkDays);

    InternshipApplication(FileHandler &handler);

private:
    void SaveDataToFile(FileHandler& handler) const;

private:
    InternshipApplicationData GetData() const
    {
        return InternshipApplicationData{
            id, status, studentId,
            firmName, firmAddress, serviceField, phoneNumber, email, website,
            authorizedPersonFullname, authorizedPersonDuty, authorizedPersonEmail, authorizedPersonTitle,
            rdActivityStatus, saturdayWorkStatus, applicationDate, internshipStart, internshipEnd,
            requestedDays, calculatedWorkDays, rejectionReason};
    }

public:
    InternshipId GetApplicationId() const { return id; }

    friend class InternshipManager;

private:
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
};