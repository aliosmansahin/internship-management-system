#pragma once

#include <string>

#include "Date.h"
#include "PhoneNumber.h"

#include "FileHandler.h"

#include "InternshipApplicationData.h"

#include "Types.h"

class InternshipManager; // Forward declaration to mark as friend

/*
    Added ENDING_APPROVED state for applications.

    WHY:
        Internship termination approval must differ from the reviewing logic.
        Thats because the reviewing logic must require the review data,
        which is not have to be ready for approval time.
*/
enum class InternshipApplicationStatus
{
    APPLICATION_PENDING,
    APPLICATION_RETURNED,
    APPLICATION_APPROVED,
    ENDING_PENDING,
    ENDING_RETURNED,
    ENDING_APPROVED, // Added for stating the application waits for a review, see above of this enum class
    REVIEWED
};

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