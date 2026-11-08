#pragma once

#include <unordered_map>
#include <optional>

#include "InternshipApplication.h"

#include "InternshipApplicationListData.h"
#include "InternshipApplicationData.h"

class InternshipManager
{
public:
    static InternshipManager &GetInstance()
    {
        static InternshipManager manager;
        return manager;
    }

    InternshipManager(const InternshipManager&) = delete;
    InternshipManager& operator=(const InternshipManager&) = delete;

public:
    std::optional<InternshipApplicationData> CreateInternshipApplication(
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

    std::optional<std::vector<InternshipApplicationListData>> GetInternshipApplicationsForListing() const;
    
    std::optional<InternshipApplicationData> GetInternshipApplicationFromId(unsigned long long appId) const;

private:
    InternshipManager();
    ~InternshipManager();

private:
    void LoadAllInternshipApplications();
    unsigned long long GenerateUniqueApplicationId() const;

private:
    std::unordered_map<unsigned long long, std::unique_ptr<InternshipApplication>> internshipApplications;
};