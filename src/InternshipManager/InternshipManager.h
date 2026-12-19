#pragma once

#include <memory>

#include <unordered_map>
#include <optional>
#include <string_view>

#include "InternshipApplication.h"
#include "InternshipTermination.h"
#include "InternshipReview.h"
#include "InternshipResult.h"

#include "InternshipApplicationListData.h"
#include "InternshipApplicationData.h"
#include "InternshipApplicationInputData.h"

#include "InternshipTerminationListData.h"
#include "InternshipTerminationData.h"

#include "InternshipReviewListData.h"

#include "InternshipResultListData.h"
#include "InternshipResultData.h"

#include "DiagnosticCollector.h"

#include "TestResult.h"
#include "TestCodes.h"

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
    /* Edits on Internship Applications from Student */
    InternshipApplicationData CreateInternshipApplication(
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
        const Date &internshipStart,
        const Date &internshipEnd,
        int requestedDays);

    InternshipApplicationData UpdateInternshipApplication(
        InternshipId applicationIdToUpdate,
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
        const Date &internshipStart,
        const Date &internshipEnd,
        int requestedDays);

    /* Edits on Internship Termination from Student */
    void SendTerminationToReview(InternshipId appId);

    /* Edits on Internship Application from Commission Member */
    void ApproveInternshipApplication(InternshipId appId) const;

    void ReturnInternshipApplication(InternshipId appId, const std::string &rejectionReason);

    /* Edits on Internship Termination from Commission Member */
    void ApproveInternshipTermination(InternshipId appId) const;

    void ReturnInternshipTermination(InternshipId appId, const std::string &rejectionReason) const;

    /* Edits on Internship Review from Commission Member */
    void ReviewInternship(InternshipId internshipId,
                          double projectScore,
                          double designScore,
                          double presentationScore,
                          double contentScore,
                          double interviewScore);

    /* Get By Id - Usable by everyone */
    InternshipApplicationData GetInternshipApplicationFromId(InternshipId appId) const;

    InternshipTerminationData GetInternshipTerminationFromId(InternshipId appId) const;

    InternshipResultData GetInternshipResultFromId(InternshipId appId) const;

    /* Get By Id - Usable by Commission Member */
    InternshipReviewData GetInternshipReviewFromId(InternshipId appId) const;

    /* Get For Listing - Usable by Student */
    std::vector<InternshipApplicationListData> GetInternshipApplicationsForListing() const;

    std::vector<InternshipTerminationListData> GetInternshipTerminationsForListing() const;

    std::vector<InternshipResultListData> GetInternshipResultsForListing() const;

    /* Get All - Usable by Commission Member */
    std::vector<InternshipApplicationListData> GetAllPendingApplications() const;

    std::vector<InternshipReviewListData> GetAllApprovedTerminations() const;

    std::vector<InternshipTerminationListData> GetAllPendingTerminations() const;

    std::vector<InternshipResultListData> GetAllReviewedInternships() const;

public:
    /* Tester functions: Do not change anything, just test the ability of the data for the intented action */
    TestResult TestInternshipApplicationInputsForCreating(const std::string &firmName,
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
                                                          const Date &internshipStart,
                                                          const Date &internshipEnd,
                                                          int requestedDays);

    TestResult TestInternshipApplicationInputsForUpdating(InternshipId applicationIdToUpdate,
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
                                                          const Date &internshipStart,
                                                          const Date &internshipEnd,
                                                          int requestedDays);

    TestResult TestInternshipTermination(InternshipId applicationId);

public:
    /* InternshipManagerErrorCodes -> string_view */
    static constexpr std::string_view ErrorCodeToString(InternshipManagerErrorCodes error) noexcept
    {
        switch (error)
        {
        /* General */
        case InternshipManagerErrorCodes::UNAUTHORIZED:
            return "Boyle bir oturum bulunamadi.";
        case InternshipManagerErrorCodes::NOTFOUND404:
            return "Boyle bir istek bulunamadi.";
        case InternshipManagerErrorCodes::BAD_INPUT:
            return "Inputlar gecersiz";

        /* Internship Application */
        case InternshipManagerErrorCodes::CALCULATED_DAYS_UNEVEN:
            return "Hesaplanan gun ile talep edilen gun sayisi ayni degildir.";
        case InternshipManagerErrorCodes::DEGREE_NOT_FINISHED:
            return "Ogrenci 2 yillik egitimini bitirmemistir.";
        case InternshipManagerErrorCodes::MINIMUM_10_DAYS_UNMET:
            return "En az 10 gunluk olan staj suresi doldurulmamistir.";
        case InternshipManagerErrorCodes::SAME_COMPANY_40_DAYS_EXCEEDED:
            return "Ayni is yerinde maksimum olan 40 gunluk staj suresi gecilmistir.";
        case InternshipManagerErrorCodes::RND_COMPANY_60_DAYS_EXCEEDED:
            return "AR-GE kurumlarinda izin verilen maksimum 60 gunluk staj suresi gecilmistir.";
        case InternshipManagerErrorCodes::MIN_20_DAYS_NOTICE_UNMET:
            return "Staj basvurusu stajin baslangicindan en az 20 gun once yapilmamistir.";
        case InternshipManagerErrorCodes::INVALID_DATE_RANGE:
            return "Girilen tarih araligi gecersizdir.";

        /* Internship Termination */
        case InternshipManagerErrorCodes::INTERNSHIP_BOOK_NOT_SUBMITTED:
            return "Staj defteri teslim edilmemistir.";
        case InternshipManagerErrorCodes::ENGINEER_DOC_NOT_SUBMITTED:
            return "Muhendis belgesi teslim edilmemistir.";
        case InternshipManagerErrorCodes::SIGNATURES_INCOMPLETE:
            return "Gerekli imzalar tamamlanmamistir.";
        case InternshipManagerErrorCodes::INSURANCE_NOT_ELIGIBLE:
            return "Sigorta durumu staj icin uygun degildir.";

        default:
            return "Bilinmeyen hata";
        }
    }

    /* InternshipManagerWarningCodes -> string_view */
    static constexpr std::string_view WarningCodeToString(InternshipManagerWarningCodes warning) noexcept
    {
        switch (warning)
        {
        /* Internship Application */
        case InternshipManagerWarningCodes::TERM_TIME_INTERNSHIP_DETECTED:
            return "Girilen tarih araligi tatil doneminde degildir veya istisnai olmayabilir.";
        case InternshipManagerWarningCodes::MAXIMUM_60_DAYS_EXCEEDED:
            return "En cok 60 gun olan zorunlu staj suresi gecilmistir.";
        case InternshipManagerWarningCodes::MISSING_QUALIFIED_ENGINEER:
            return "Secili kurumda yetkili muhendis personeli calismamaktadir.";

        /* Internship Termination */
        case InternshipManagerWarningCodes::NOT_EQUAL_INTERNSHIP_DAYS:
            return "Yapilan staj gunu basvuruda belirtilen gun ile ayni degildir.";

        default:
            return "Bilinmeyen uyari";
        }
    }

public:
    /* InternshipApplicationStatus -> string_view */
    static constexpr std::string_view ApplicationStatusToString(InternshipApplicationStatus status) noexcept
    {
        switch (status)
        {
        case InternshipApplicationStatus::APPLICATION_PENDING:
            return "BASVURU_BEKLIYOR";
        case InternshipApplicationStatus::APPLICATION_RETURNED:
            return "BASVURU_IADE";
        case InternshipApplicationStatus::APPLICATION_APPROVED:
            return "BASVURU_ONAYLANDI";
        case InternshipApplicationStatus::ENDING_PENDING:
            return "SONLANDIRMA_BEKLIYOR";
        case InternshipApplicationStatus::ENDING_APPROVED:
            return "SONLANDIRMA_ONAYLANDI";
        case InternshipApplicationStatus::ENDING_RETURNED:
            return "SONLANDIRMA_IADE";
        case InternshipApplicationStatus::REVIEWED:
            return "STAJ_DEGERLENDIRILDI";
        default:
            return "BILINMIYOR";
        }
    }

private:
    InternshipManager();
    ~InternshipManager();

private:
    /* Loader functions for data from files */
    void LoadAllInternshipApplications();
    void LoadAllInternshipTerminations();
    void LoadAllInternshipReviews();
    void LoadAllInternshipResults();

    /* Saver functions for data to files */
    void SaveAllInternshipApplications();
    void SaveAllInternshipTerminations();
    void SaveAllInternshipReviews();
    void SaveAllInternshipResults();

    void SaveAllInternshipData(); // Calls all above, added to be able to call and save all data everytime easily

private:
    InternshipId GenerateUniqueApplicationId() const;

private:
    /* Student data from current session */
    StudentId GetStudentIdFromSession() const;
    int GetStudentSemesterCountFromSession() const;
    std::string GetMajorFromSession() const;

private:
    /* Fills the student data */
    InternshipApplicationData LoadInternshipApplicationData(InternshipApplication *app) const;

private:
    /* Helper checker functions */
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
    DiagnosticCollector<InternshipManagerWarningCodes> *warningCollector;

private:
    /* Data loaded from file */
    std::unordered_map<InternshipId, std::unique_ptr<InternshipApplication>> internshipApplications;
    std::unordered_map<InternshipId, std::unique_ptr<InternshipTermination>> internshipTerminations;
    std::unordered_map<InternshipId, std::unique_ptr<InternshipReview>> internshipReviews;
    std::unordered_map<InternshipId, std::unique_ptr<InternshipResult>> internshipResults;
};