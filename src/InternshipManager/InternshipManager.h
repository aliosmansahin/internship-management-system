#pragma once

#include <memory>

#include <unordered_map>
#include <optional>
#include <string_view>

#include "InternshipApplication.h"

#include "InternshipApplicationListData.h"
#include "InternshipApplicationData.h"
#include "InternshipApplicationInputData.h"

#include "ScopeGuard.h"
#include "DiagnosticCollector.h"

#include "TestResult.h"

enum class InternshipManagerErrorCodes
{
    UNAUTHORIZED,                     // Boyle bir oturum bulunamadi.
    CALCULATED_DAYS_UNEVEN,           // Hesaplanan gun ile talep edilen gun sayisi uyusmuyor.
    DEGREE_NOT_FINISHED,              // Ogrneci 4 yillik egitimini tamamlamamis.
    MINIMUM_10_DAYS_UNMET,            // En az 10 gunluk sure doldurulmamis.
    MAXIMUM_60_DAYS_EXCEEDED,         // En cok 60 gun olan staj suresi gecilmis.
    SAME_COMPANY_40_DAYS_EXCEEDED,    // Ayni is yerinde maximum olan 40 gunluk sure gecilmis.
    RND_COMPANY_60_DAYS_EXCEEDED,     // AR-GE kurumlarinda maximum 60 gunluk sure gecilmis.
    MIN_20_DAYS_NOTICE_UNMET,         // Basvuru baslangıctan en az 20 gun önce yapılmamis.
    INVALID_DATE_RANGE,               // Girilen tarih araligi gecersiz
    SUNDAY_INCLUDED_AS_WORKDAY,       // Pazar gunu is gunu olarak secildi/hesaplandi
    SATURDAY_WORK_NOT_SUPPORTED,      // Kurum cumartesi gunlerinde calismiyor, is gunu gecersiz
    PUBLIC_HOLIDAY_INCLUDED,          // Resmi tatil is gunu hesabina dahil edildi
    UNRELATED_FIELD,                  // Kurum ile ogrencinin bolumu-alani alakasizdir.
    MISSING_QUALIFIED_ENGINEER,       // Kurumda uygun muhendislik personeli bulunmuyor.
    TERM_TIME_INTERNSHIP_NOT_ALLOWED, // Ogrenci staji tatil disinda veya istisnasiz bir surecte olusturdu.
    NOTFOUND404,                      // Istek bulunamamistir.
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

    InternshipApplicationData UpdateInternshipApplication(
        unsigned long long applicationIdToUpdate,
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

    std::vector<InternshipApplicationListData> GetReturnedInternshipApplicationsForListing() const;

    InternshipApplicationData GetInternshipApplicationFromId(unsigned long long appId) const;

    std::vector<InternshipApplicationListData> GetAllPendingApplications() const;

    void ApproveInternshipApplication(unsigned long long appId) const;

    void ReturnInternshipApplication(unsigned long long appId, const std::string &rejectionReason);

public:
    TestResult TestInternshipApplicationInputsForCreating(const std::string &firmName,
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

    TestResult TestInternshipApplicationInputsForUpdating(unsigned long long applicationIdToUpdate,
                                                    const std::string& firmName,
                                                    const std::string& firmAddress,
                                                    const std::string& serviceField,
                                                    unsigned long long phoneNumber,
                                                    const std::string& email,
                                                    const std::string& website,
                                                    const std::string& authorizedPersonFullname,
                                                    const std::string& authorizedPersonDuty,
                                                    const std::string& authorizedPersonEmail,
                                                    const std::string& authorizedPersonTitle,
                                                    bool rdActivityStatus,
                                                    bool saturdayWorkStatus,
                                                    const Date& internshipStart,
                                                    const Date& internshipEnd,
                                                    int requestedDays);

public:
    /* InternshipManagerErrorCodes -> string_view */
    static constexpr std::string_view ErrorCodeToString(InternshipManagerErrorCodes error) noexcept
    {
        switch (error)
        {
        case InternshipManagerErrorCodes::UNAUTHORIZED:
            return "Boyle bir oturum bulunamadi.";
        case InternshipManagerErrorCodes::CALCULATED_DAYS_UNEVEN:
            return "Hesaplanan gun ile talep edilen gun sayisi ayni degildir.";
        case InternshipManagerErrorCodes::DEGREE_NOT_FINISHED:
            return "Ogrenci 4 yillik egitimini bitirmemistir.";
        case InternshipManagerErrorCodes::MINIMUM_10_DAYS_UNMET:
            return "En az 10 gunluk olan staj suresi doldurulmamistir.";
        case InternshipManagerErrorCodes::MAXIMUM_60_DAYS_EXCEEDED:
            return "En cok 60 gun olan staj suresi gecilmistir.";
        case InternshipManagerErrorCodes::SAME_COMPANY_40_DAYS_EXCEEDED:
            return "Ayni is yerinde maksimum olan 40 gunluk staj suresi gecilmistir.";
        case InternshipManagerErrorCodes::RND_COMPANY_60_DAYS_EXCEEDED:
            return "AR-GE kurumlarinda izin verilen maksimum 60 gunluk staj suresi gecilmistir.";
        case InternshipManagerErrorCodes::MIN_20_DAYS_NOTICE_UNMET:
            return "Staj basvurusu stajin baslangicindan en az 20 gun once yapilmamistir.";
        case InternshipManagerErrorCodes::INVALID_DATE_RANGE:
            return "Girilen tarih araligi gecersizdir.";
        case InternshipManagerErrorCodes::SUNDAY_INCLUDED_AS_WORKDAY:
            return "Pazar gunleri is gunu olarak sayilmadigindan girdi sayilmamistir.";
        case InternshipManagerErrorCodes::SATURDAY_WORK_NOT_SUPPORTED:
            return "Secili kurumda cumartesi gunleri calisma olmadigi icin girdi sayilmamistir.";
        case InternshipManagerErrorCodes::PUBLIC_HOLIDAY_INCLUDED:
            return "Secili gunler resmi tatil gunlerine denk geldigi icin girdi sayilmamistir.";
        case InternshipManagerErrorCodes::UNRELATED_FIELD:
            return "Secili kurumun calismalari ile ogrencinin bolumu-alani uyusmadigindan girdi sayilmamistir.";
        case InternshipManagerErrorCodes::MISSING_QUALIFIED_ENGINEER:
            return "Secili kurumda yetkili muhendis personeli calismadigindan girdi sayilmamistir.";
        case InternshipManagerErrorCodes::TERM_TIME_INTERNSHIP_NOT_ALLOWED:
            return "Girilen tarih araligi tatil doneminde olmadigindan veya istisnai izin alinmadigindan kabul edilmemistir.";
        case InternshipManagerErrorCodes::NOTFOUND404:
            return "Boyle bir istek bulunamadi.";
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
    int GetStudentSemesterCountFromSession() const;
    int GetMajorFromSession() const;

    InternshipApplicationData LoadInternshipApplicationData(InternshipApplication *app) const;

    void CheckForInternshipApplicationInputsForCreating(const InternshipApplicationInputData &data, const Date &applicationDate, int calculatedWorkdays); // Throws if it fails
    void CheckForInternshipApplicationInputsForUpdating(const InternshipApplicationInputData &data, int calculatedWorkdays);
    void CheckForInternshipApplicationInputsForGeneralFields(const InternshipApplicationInputData &data, int calculatedWorkdays); // To prevent code duplication

    void CheckFirmAllowed(const InternshipApplicationInputData &data, int calculatedWorkdays); // Throws error code if the max days of work in that firm is exceeded

private:
    /* Diagnostic collectors (warnings and errors) */
    /*
        Why we use class member pointer of error list:

        Each calls for create, update, etc.. (the requests) (actually might occur an error),
        if there is an error or error list, we will give them to the user,
        We might use a lot of functions, and in each function, we have to access the error list of the requested
        process, the solution is to create an error list inside the request function,
        and with scope guard, we will prevent dangling pointer after the request is over
    */
    DiagnosticCollector<InternshipManagerErrorCodes> *errorCollector;

private:
    std::unordered_map<unsigned long long, std::unique_ptr<InternshipApplication>> internshipApplications;
};