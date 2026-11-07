#pragma once

#include <unordered_map>

#include "InternshipApplication.h"

struct InternshipApplicationListData
{
    std::string title;
    unsigned long long id;
};

class InternshipManager
{
public:
    static InternshipManager &GetInstance()
    {
        static InternshipManager manager;
        return manager;
    }

public:
    void CreateInternshipApplication(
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

    std::vector<InternshipApplicationListData> GetInternshipApplicationsForListing();

    const InternshipApplication *GetInternshipApplicationFromId(unsigned long long appId) const;

private:
    InternshipManager();
    ~InternshipManager();

private:
    void LoadAllInternshipApplications();

private:
    std::unordered_map<unsigned long long, std::unique_ptr<InternshipApplication>> internshipApplications;
};