#include "InternshipManager.h"

#include "FileHandler.h"
#include "Date.h"
#include "SessionManager.h"
#include "WorkdayCalculator.h"

std::optional<InternshipApplicationData> InternshipManager::CreateInternshipApplication(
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
    int requestedDays)
{
    if (!SessionManager::GetInstance().HasLoggedInAsStudent())
        return std::nullopt;

    const Student *student = SessionManager::GetInstance().GetLoggedInStudent();

    if (!student)
        return std::nullopt;

    int studentId = student->GetStudentId();

    Date applicationDate;

    int calculcatedWorkdays = WorkdayCalculator::CalculateWorkdayCountBetweenDates(internshipStart, internshipEnd, !saturdayWorkStatus);

    if (calculcatedWorkdays != requestedDays)
        throw std::invalid_argument("calculated workday count does not equal to requested workday count"); // TODO: Add warning message

    std::unique_ptr<InternshipApplication>
        newApplication(
            new InternshipApplication(
                GenerateUniqueApplicationId(),
                studentId,
                firmName,
                firmAddress,
                serviceField,
                phoneNumber,
                email,
                website,
                authorizedPersonFullname,
                authorizedPersonDuty,
                authorizedPersonEmail,
                authorizedPersonTitle,
                rdActivityStatus,
                saturdayWorkStatus,
                applicationDate,
                internshipStart,
                internshipEnd,
                requestedDays,
                calculcatedWorkdays));

    InternshipApplicationData data = newApplication->GetData();

    internshipApplications.insert({newApplication->GetApplicationId(), std::move(newApplication)});

    return data;
}

std::optional<std::vector<InternshipApplicationListData>> InternshipManager::GetInternshipApplicationsForListing() const
{
    /* Get current student to take applications of */
    if (!SessionManager::GetInstance().HasLoggedInAsStudent())
        return std::nullopt;

    const Student *student = SessionManager::GetInstance().GetLoggedInStudent();

    if (!student)
        return std::nullopt;

    int studentId = student->GetStudentId();

    /* A minimal data of internship applications for listing */
    std::vector<InternshipApplicationListData> data;

    for (const auto &[id, application] : internshipApplications)
    {
        if (application->studentId != studentId)
            continue;

        data.push_back({application->firmName, id});
    }

    return data;
}

std::optional<InternshipApplicationData> InternshipManager::GetInternshipApplicationFromId(unsigned long long appId) const
{
    if (!SessionManager::GetInstance().HasLoggedInAsStudent())
        return std::nullopt;

    const Student *student = SessionManager::GetInstance().GetLoggedInStudent();

    if (!student)
        return std::nullopt;

    int studentId = student->GetStudentId();

    auto iter = internshipApplications.find(appId);

    if (iter != internshipApplications.end())
    {
        if (iter->second->studentId != studentId)
            return std::nullopt;

        return iter->second->GetData();
    }

    return std::nullopt;
}

InternshipManager::InternshipManager()
{
    /*
        Here, the class loads all the internship applications, end requests, etc...,
        We are loading all data from files,
        so it is the efficient way to store them in the ram
    */

    LoadAllInternshipApplications();
}

InternshipManager::~InternshipManager()
{
    // TODO: Save data
}

void InternshipManager::LoadAllInternshipApplications()
{
    FileHandler handler("basvurular.txt", "=", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return;

    /* This sequence requires the input file guarantee, last line of file is empty line */
    while (!handler.IsEndOfFile())
    {
        /* Create the internship application, after that, use all data until reaching empty line */
        std::unique_ptr<InternshipApplication> internshipApplication(new InternshipApplication(handler));

        internshipApplications.insert({internshipApplication->GetApplicationId(), std::move(internshipApplication)});
    }
}

unsigned long long InternshipManager::GenerateUniqueApplicationId() const
{
    unsigned long long currentTest = 1001;

    while (internshipApplications.find(currentTest) != internshipApplications.end())
        currentTest++;

    return currentTest;
}
