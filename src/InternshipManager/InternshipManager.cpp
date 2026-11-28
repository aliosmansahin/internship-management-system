#include "InternshipManager.h"

#include "FileHandler.h"
#include "Date.h"
#include "SessionManager.h"
#include "WorkdayCalculator.h"

InternshipApplicationData InternshipManager::CreateInternshipApplication(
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
    int studentId = GetStudentIdFromSession();

    Date applicationDate;

    int calculcatedWorkdays = WorkdayCalculator::CalculateWorkdayCountBetweenDates(internshipStart, internshipEnd, !saturdayWorkStatus);

    if (calculcatedWorkdays != requestedDays)
        throw InternshipManagerErrorCodes::CALCULATED_DAYS_UNEVEN;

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

std::vector<InternshipApplicationListData> InternshipManager::GetInternshipApplicationsForListing() const
{
    /* Get current student to take applications of */
    int studentId = GetStudentIdFromSession();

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

InternshipApplicationData InternshipManager::GetInternshipApplicationFromId(unsigned long long appId) const
{
    int studentId = GetStudentIdFromSession();

    auto iter = internshipApplications.find(appId);

    if (iter != internshipApplications.end())
    {
        if (iter->second->studentId != studentId)
            throw InternshipManagerErrorCodes::NOTFOUND404;

        return iter->second->GetData();
    }

    throw InternshipManagerErrorCodes::NOTFOUND404;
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
    FileHandler handler("test_data/basvurular.txt", "=", FileHandlerMode::READ);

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

int InternshipManager::GetStudentIdFromSession() const
{
    if (!SessionManager::GetInstance().HasLoggedInAsStudent())
        throw InternshipManagerErrorCodes::UNAUTHORIZED;

    const Student *student = SessionManager::GetInstance().GetLoggedInStudent();

    if (!student)
        throw InternshipManagerErrorCodes::UNAUTHORIZED;

    int studentId = student->GetStudentId();
    return studentId;
}
