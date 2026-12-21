#pragma once

#include <memory>

#include <unordered_map>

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
#include "InternshipReviewInputData.h"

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
    void CreateInternshipApplication(const InternshipApplicationInputData& applicationInputData);

    void UpdateInternshipApplication(
        InternshipId applicationIdToUpdate,
        const InternshipApplicationInputData& applicationInputData);

    /* Edits on Internship Termination from Student */
    void SendTerminationToReview(InternshipId appId);

    /* Edits on Internship Application from Commission Member */
    void ApproveInternshipApplication(InternshipId appId) const;

    void ReturnInternshipApplication(InternshipId appId, const std::string &rejectionReason) const;

    /* Edits on Internship Termination from Commission Member */
    void ApproveInternshipTermination(InternshipId appId) const;

    void ReturnInternshipTermination(InternshipId appId, const std::string &rejectionReason) const;

    /* Edits on Internship Review from Commission Member */
    void ReviewInternship(InternshipId internshipId,
                          const InternshipReviewInputData& reviewInputData);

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
    TestResult TestInternshipApplicationInputsForCreating(const InternshipApplicationInputData& applicationInputData);

    TestResult TestInternshipApplicationInputsForUpdating(
        InternshipId applicationIdToUpdate,
        const InternshipApplicationInputData& applicationInputData);

    TestResult TestInternshipTermination(InternshipId applicationId);

private:
    InternshipManager();
    ~InternshipManager();

private:
    /* Loader functions for data from files */
    void LoadAllInternshipApplications();
    void LoadAllInternshipReviews();
    void LoadAllInternshipResults();

    /* Saver functions for data to files */
    void SaveAllInternshipApplications() const;
    void SaveAllInternshipReviews() const;
    void SaveAllInternshipResults() const;

    void SaveAllInternshipData() const; // Calls all above, added to be able to call and save all data everytime easily

    void EnsureSaveFolder() const;

    /*
        Load termination data from file

        This because the termination files come from
        outside and can change while the program is running
        so each time load its state,
        if it does not exist anymore, erase the cache
    */
    void LoadInternshipTerminationFromFile(InternshipId internshipId) const;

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

    void CheckEmptyInputsForInternshipApplication(const InternshipApplicationInputData& data); // Check for the input fields if any of them is empty, adds warnings

    void CheckEmptyInputsForInternshipReview(const InternshipReviewInputData& data);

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
    mutable std::unordered_map<InternshipId, std::unique_ptr<InternshipTermination>> internshipTerminations;
    std::unordered_map<InternshipId, std::unique_ptr<InternshipReview>> internshipReviews;
    std::unordered_map<InternshipId, std::unique_ptr<InternshipResult>> internshipResults;
};