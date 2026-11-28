#pragma once

#include <memory>

#include <unordered_map>
#include <optional>
#include <string_view>

#include "InternshipApplication.h"

#include "InternshipApplicationListData.h"
#include "InternshipApplicationData.h"

enum class InternshipManagerErrorCodes
{
    UNAUTHORIZED,
    CALCULATED_DAYS_UNEVEN,
    NOTFOUND404,
};

class InternshipManager
{
public:
    static InternshipManager &GetInstance()
    {
        static InternshipManager manager;
        return manager;
    }

    InternshipManager(const InternshipManager &) = delete;
    InternshipManager &operator=(const InternshipManager &) = delete;

public:
    InternshipApplicationData CreateInternshipApplication(
        const std::string &firmName,
        const std::string &firmAddress,
        const std::string &serviceField,
        unsigned long long phoneNumber,
        const std::string &email,
        const std::string &website,
        const std::string &authorizedPersonFullname,
        const std::string &authorizedPersonDuty,
        const std::string &authorizedPersonEmail,
        const std::string &authorizedPersonTitle,
        bool rdActivityStatus,
        bool saturdayWorkStatus,
        const Date &internshipStart,
        const Date &internshipEnd,
        int requestedDays);

    std::vector<InternshipApplicationListData> GetInternshipApplicationsForListing() const;

    InternshipApplicationData GetInternshipApplicationFromId(unsigned long long appId) const;

    /* InternshipManagerErrorCodes -> string_view */
    static constexpr std::string_view ErrorCodeToString(InternshipManagerErrorCodes error) noexcept
    {
        switch (error)
        {
        case InternshipManagerErrorCodes::CALCULATED_DAYS_UNEVEN:
            return "Hesaplanan gun ile talep edilen gun ayni değil";
        case InternshipManagerErrorCodes::NOTFOUND404:
            return "Bulunamadi";
        case InternshipManagerErrorCodes::UNAUTHORIZED:
            return "Oturum yok";
        default:
            return "Bilinmeyen hata";
        }
    }

private:
    InternshipManager();
    ~InternshipManager();

private:
    void LoadAllInternshipApplications();
    unsigned long long GenerateUniqueApplicationId() const;
    int GetStudentIdFromSession() const;

private:
    std::unordered_map<unsigned long long, std::unique_ptr<InternshipApplication>> internshipApplications;
};