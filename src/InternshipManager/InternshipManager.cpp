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

    int semesterCount = GetStudentSemesterCountFromSession();

    if (semesterCount < 8)
        throw InternshipManagerErrorCodes::DEGREE_NOT_FINISHED;

    if (calculcatedWorkdays < 10)
        throw InternshipManagerErrorCodes::MINIMUM_10_DAYS_UNMET;

    // if ()
    //     throw InternshipManagerErrorCodes::SAME_COMPANY_40_DAYS_EXCEEDED;
    //
    // if ()
    //     throw InternshipManagerErrorCodes::RND_COMPANY_60_DAYS_EXCEEDED;
    //
    // if ()
    //     throw InternshipManagerErrorCodes::UNRELATED_FIELD;
    //
    // if ()
    //     throw InternshipManagerErrorCodes::MISSING_QUALIFIED_ENGINEER;
    //
    // TODO:: check for workdays in company and company type, check field and qualified staff

    if (applicationDate.GetDayDifferenceBetween(internshipStart) < 20)
        throw InternshipManagerErrorCodes::MIN_20_DAYS_NOTICE_UNMET;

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

InternshipApplicationData InternshipManager::UpdateInternshipApplication(
    unsigned long long applicationIdToUpdate, const std::string &firmName, const std::string &firmAddress,
    const std::string &serviceField, unsigned long long phoneNumber, const std::string &email,
    const std::string &website, const std::string &authorizedPersonFullname, const std::string &authorizedPersonDuty,
    const std::string &authorizedPersonEmail, const std::string &authorizedPersonTitle, bool rdActivityStatus,
    bool saturdayWorkStatus, const Date &internshipStart, const Date &internshipEnd, int requestedDays)
{
    int studentID = GetStudentIdFromSession();

    auto iter = internshipApplications.find(applicationIdToUpdate);
    // Check if the logged in user created this application
    if (iter == internshipApplications.end())
        throw InternshipManagerErrorCodes::NOTFOUND404;

    if (!iter->second || !iter->second.get())
        throw InternshipManagerErrorCodes::NOTFOUND404;

    if (iter->second->studentId != studentID)
        throw InternshipManagerErrorCodes::NOTFOUND404;

    iter->second->firmName = firmName;

    iter->second->firmAddress = firmAddress;

    iter->second->serviceField = serviceField;

    iter->second->phoneNumber = phoneNumber;

    iter->second->email = email;

    iter->second->website = website;

    iter->second->authorizedPersonFullname = authorizedPersonFullname;

    iter->second->authorizedPersonDuty = authorizedPersonDuty;

    iter->second->authorizedPersonEmail = authorizedPersonEmail;

    iter->second->authorizedPersonTitle = authorizedPersonTitle;

    iter->second->rdActivityStatus = rdActivityStatus;

    iter->second->saturdayWorkStatus = saturdayWorkStatus;

    iter->second->internshipStart = internshipStart;

    iter->second->internshipEnd = internshipEnd;

    iter->second->requestedDays = requestedDays;

    return iter->second->GetData();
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

std::vector<InternshipApplicationListData> InternshipManager::GetReturnedInternshipApplicationsForListing() const
{
    /* Get current student to take applications of */
    int studentId = GetStudentIdFromSession();

    /* A minimal data of internship applications for listing */
    std::vector<InternshipApplicationListData> data;

    for (const auto &[id, application] : internshipApplications)
    {
        if (application->studentId != studentId || application->status != InternshipApplicationStatus::APPLICATION_RETURNED)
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

std::vector<InternshipApplicationListData> InternshipManager::GetAllPendingApplications() const
{
    /*
        Burada şuan giriş yapmış olan kullanıcının bir komisyon üyesi olup olmadığı kontrol edilecek.
        Değilse throw UNAUTHORIZED veya NOTFOUND404 dönülebilir ama normalde bunun için FORBIDDEN dönülür.

        sonra tüm bekleyen başvurulardan InternshipApplicationListData oluşturulacak ve vector e push_back edilecek
        GetReturnedInternshipApplicationsForListing fonksiyonundan bakabilirsin.
        id olarak kesinlikle başvuru id sini gönder,
        title olarak ise firma adı veya öğrenci adı gönderilebilir,
        fakat öğrenci adı göndermek için öğrencilerden isim getirmek gerekiyor. (daha eklenmemiş)

        staj komisyonunun öğrenci ismini görebilmesi gerekiyor,
        bunun için öğrenci bilgisi getirecek bir sistem yazılacak ama sadece staj komisyonu erişebilecek.

        bu sistemi yazana kadar şimdilik firma adı döndür.
    */

    return std::vector<InternshipApplicationListData>();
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

int InternshipManager::GetStudentSemesterCountFromSession() const
{
    const Student *student = SessionManager::GetInstance().GetLoggedInStudent();

    int semesterCount = student->GetSemesterCount();
    return semesterCount;
}