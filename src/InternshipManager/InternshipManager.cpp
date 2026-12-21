#include "InternshipManager.h"

#include <array>
#include <filesystem>
#include <iterator>

#include "FileHandler.h"
#include "Date.h"
#include "SessionManager.h"
#include "WorkdayCalculator.h"
#include "DataGetter.h"

#include "DiagnosticMacro.h"
#include "ScopeGuard.h"

#include "SemesterHandler.h"

#include "InternshipResultCalculator.h"

#include "FilePath.h"

#include "RoleHandler.h"

#include "Util.h"

void InternshipManager::CreateInternshipApplication(const InternshipApplicationInputData& applicationInputData)
{
    DIAGNOSTIC_INIT_THROWS(InternshipManagerErrorCodes, errorCollector); // Any additions throws

    /*
        We want to use only errors outside this method,
        to be able to not catching them, we are initializing the warningCollector,
        so only will pushes new Warnings
    */
    DIAGNOSTIC_INIT(InternshipManagerWarningCodes, warningCollector);

    StudentId studentId = GetStudentIdFromSession();

    Date applicationDate;

    int calculatedWorkdays = -1;

    try
    {
        calculatedWorkdays = WorkdayCalculator::CalculateWorkdayCountBetweenDates(applicationInputData.internshipStart, applicationInputData.internshipEnd, !applicationInputData.saturdayWorkStatus);
    }
    catch (const std::exception &e)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::INVALID_DATE_RANGE);
    }

    /* Because we marked to throw the errorCollector, it will throw */
    CheckForInternshipApplicationInputsForCreating(applicationInputData, applicationDate, calculatedWorkdays);

    std::unique_ptr<InternshipApplication>
        newApplication(
            new InternshipApplication(
                GenerateUniqueApplicationId(),
                studentId,
                applicationInputData.firmName,
                applicationInputData.firmAddress,
                applicationInputData.serviceField,
                applicationInputData.phoneNumber,
                applicationInputData.email,
                applicationInputData.website,
                applicationInputData.authorizedPersonFullname,
                applicationInputData.authorizedPersonDuty,
                applicationInputData.authorizedPersonEmail,
                applicationInputData.authorizedPersonTitle,
                applicationInputData.rdActivityStatus,
                applicationInputData.saturdayWorkStatus,
                applicationDate,
                applicationInputData.internshipStart,
                applicationInputData.internshipEnd,
                applicationInputData.requestedDays,
                calculatedWorkdays));

    InternshipApplicationData data = newApplication->GetData();

    internshipApplications.insert({newApplication->GetApplicationId(), std::move(newApplication)});

    /* Save internship applications for changes above */
    SaveAllInternshipApplications();
}

void InternshipManager::UpdateInternshipApplication(
    InternshipId applicationIdToUpdate,
    const InternshipApplicationInputData& applicationInputData)
{
    DIAGNOSTIC_INIT_THROWS(InternshipManagerErrorCodes, errorCollector); // Any additions throw

    /*
        We want to use only errors outside this method,
        to be able to not catching them, we are initializing the warningCollector,
        so only will pushes new Warnings
    */
    DIAGNOSTIC_INIT(InternshipManagerWarningCodes, warningCollector);

    StudentId studentID = GetStudentIdFromSession();

    auto iter = internshipApplications.find(applicationIdToUpdate);
    // Check if the logged in user created this application
    if (iter == internshipApplications.end())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    if (!iter->second || !iter->second.get())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    if (iter->second->studentId != studentID)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    if (iter->second->status != InternshipApplicationStatus::APPLICATION_RETURNED)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    int calculatedWorkdays = -1;

    try
    {
        calculatedWorkdays = WorkdayCalculator::CalculateWorkdayCountBetweenDates(applicationInputData.internshipStart, applicationInputData.internshipEnd, !applicationInputData.saturdayWorkStatus);
    }
    catch (const std::exception &e)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::INVALID_DATE_RANGE);
    }

    CheckForInternshipApplicationInputsForUpdating(applicationInputData, calculatedWorkdays);

    iter->second->firmName = applicationInputData.firmName;

    iter->second->firmAddress = applicationInputData.firmAddress;

    iter->second->serviceField = applicationInputData.serviceField;

    iter->second->phoneNumber = applicationInputData.phoneNumber;

    iter->second->email = applicationInputData.email;

    iter->second->website = applicationInputData.website;

    iter->second->authorizedPersonFullname = applicationInputData.authorizedPersonFullname;

    iter->second->authorizedPersonDuty = applicationInputData.authorizedPersonDuty;

    iter->second->authorizedPersonEmail = applicationInputData.authorizedPersonEmail;

    iter->second->authorizedPersonTitle = applicationInputData.authorizedPersonTitle;

    iter->second->rdActivityStatus = applicationInputData.rdActivityStatus;

    iter->second->saturdayWorkStatus = applicationInputData.saturdayWorkStatus;

    iter->second->internshipStart = applicationInputData.internshipStart;

    iter->second->internshipEnd = applicationInputData.internshipEnd;

    iter->second->requestedDays = applicationInputData.requestedDays;

    iter->second->calculatedWorkDays = calculatedWorkdays;

    /* Switch back to pending status after editing the application */
    iter->second->status = InternshipApplicationStatus::APPLICATION_PENDING;
    iter->second->rejectionReason = "";

    /* Save internship applications for changes above */
    SaveAllInternshipApplications();
}

std::vector<InternshipApplicationListData> InternshipManager::GetInternshipApplicationsForListing() const
{
    /* Get current student to take applications of */
    StudentId studentId = GetStudentIdFromSession();

    /* A minimal data of internship applications for listing */
    std::vector<InternshipApplicationListData> data;

    for (const auto &[id, application] : internshipApplications)
    {
        if (application->studentId != studentId ||
            (application->status != InternshipApplicationStatus::APPLICATION_PENDING &&
             application->status != InternshipApplicationStatus::APPLICATION_RETURNED &&
             application->status != InternshipApplicationStatus::APPLICATION_APPROVED))
            continue;

        data.push_back({application->firmName, id});
    }

    return data;
}

InternshipApplicationData InternshipManager::GetInternshipApplicationFromId(InternshipId appId) const
{
    /*
        Student and commission member will be able to call this function,
        But on student sessions, only the internship applications of the current student will be returned
        On commission member, every student will be to be get
    */

    StudentId studentId = SessionManager::GetInstance().HasLoggedInAsStudent() ? GetStudentIdFromSession() : -1;

    auto iter = internshipApplications.find(appId);

    if (iter != internshipApplications.end())
    {
        if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() && iter->second->studentId != studentId)
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

        /* Here we are loading the student full name from the student id of the internship */
        return LoadInternshipApplicationData(iter->second.get());
    }

    DIAGNOSTIC_THROW(InternshipManagerErrorCodes::NOTFOUND404);
}

std::vector<InternshipApplicationListData> InternshipManager::GetAllPendingApplications() const
{
    if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() ||
        !SessionManager::GetInstance().GetLoggedInCommissionMember())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);

    std::vector<InternshipApplicationListData> data;

    for (const auto &[id, application] : internshipApplications)
    {
        if (!application || application->status != InternshipApplicationStatus::APPLICATION_PENDING)
            continue;

        /* Get student name and insert it into title of data to be respond */
        StudentData student = DataGetter::GetStudentFromId(application->studentId);

        if (student.studentId == -1)
        {
            // Send the data with a student could not get indicator
            data.push_back({"_STUDENT_NOT_FOUND_", id});
        }
        else
        {
            data.push_back({student.studentFirstName + " " + student.studentLastName, id});
        }
    }

    return data;
}

void InternshipManager::ReturnInternshipApplication(InternshipId appId, const std::string &rejectionReason) const
{
    if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() ||
        !SessionManager::GetInstance().GetLoggedInCommissionMember())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);

    auto iter = internshipApplications.find(appId);

    if (iter == internshipApplications.end() || !iter->second || !iter->second.get())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    if (iter->second->status != InternshipApplicationStatus::APPLICATION_PENDING)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    iter->second->status = InternshipApplicationStatus::APPLICATION_RETURNED;
    iter->second->rejectionReason = rejectionReason;

    /* Save applications for changes above */
    SaveAllInternshipApplications();
}

std::vector<InternshipTerminationListData> InternshipManager::GetInternshipTerminationsForListing() const
{
    /*
        Handling the terminations via listing requires application for checking status,
        so returns the TerminationListData but uses the applications
    */

    /* Get current student to take applications of */
    StudentId studentId = GetStudentIdFromSession();

    /* A minimal data of internship applications for listing */
    std::vector<InternshipTerminationListData> data;

    for (const auto &[id, application] : internshipApplications)
    {
        /* Qualified statuses for applications */
        if (application->studentId != studentId ||
            (application->status != InternshipApplicationStatus::APPLICATION_APPROVED &&
             application->status != InternshipApplicationStatus::ENDING_PENDING &&
             application->status != InternshipApplicationStatus::ENDING_RETURNED &&
             application->status != InternshipApplicationStatus::ENDING_APPROVED))
            continue;

        data.push_back({application->firmName, id});
    }

    return data;
}

std::vector<InternshipResultListData> InternshipManager::GetInternshipResultsForListing() const
{
    /*
        Handling the results via listing requires application for checking status,
        so returns the ResultListData but uses the applications
    */

    /* Get current student to take applications of */
    StudentId studentId = GetStudentIdFromSession();

    /* A minimal data of internship applications for listing */
    std::vector<InternshipResultListData> data;

    for (const auto &[id, application] : internshipApplications)
    {
        /* Qualified statuses for applications */
        if (application->studentId != studentId || application->status != InternshipApplicationStatus::REVIEWED)
            continue;

        data.push_back({application->firmName, id});
    }

    return data;
}

InternshipTerminationData InternshipManager::GetInternshipTerminationFromId(InternshipId appId) const
{
    /*
       Student and commission member will be able to call this function,
       But on student sessions, only the internship terminations of the current student will be returned
       On commission member, every student will be to be get
    */
    StudentId studentId = SessionManager::GetInstance().HasLoggedInAsStudent() ? GetStudentIdFromSession() : -1;

    LoadInternshipTerminationFromFile(appId);

    auto iter = internshipTerminations.find(appId);

    if (iter != internshipTerminations.end())
    {
        if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() && iter->second->studentId != studentId)
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

        /* Return data copy DTO of the termination */
        return iter->second.get()->GetData();
    }

    DIAGNOSTIC_THROW(InternshipManagerErrorCodes::NOTFOUND404);
}

InternshipResultData InternshipManager::GetInternshipResultFromId(InternshipId appId) const
{
    /*
       Student and commission member will be able to call this function,
       But on student sessions, only the internship results of the current student will be returned
       On commission member, every student will be to be get
    */
    StudentId studentId = SessionManager::GetInstance().HasLoggedInAsStudent() ? GetStudentIdFromSession() : -1;

    auto iter = internshipResults.find(appId);

    if (iter != internshipResults.end())
    {
        if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() && iter->second->studentId != studentId)
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

        /* Return data copy DTO of the result */
        return iter->second.get()->GetData();
    }

    DIAGNOSTIC_THROW(InternshipManagerErrorCodes::NOTFOUND404);
}

InternshipReviewData InternshipManager::GetInternshipReviewFromId(InternshipId appId) const
{
    /*
        Only Commission Members will be able to use this function
        And they can get all reviews
    */
    auto iter = internshipReviews.find(appId);

    if (iter != internshipReviews.end())
    {
        if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember())
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

        /* Return data copy DTO of the result */
        return iter->second.get()->GetData();
    }

    DIAGNOSTIC_THROW(InternshipManagerErrorCodes::NOTFOUND404);
}

void InternshipManager::SendTerminationToReview(InternshipId appId)
{
    DIAGNOSTIC_INIT_THROWS(InternshipManagerErrorCodes, errorCollector); // Any additions throw

    StudentId studentId = GetStudentIdFromSession();

    LoadInternshipTerminationFromFile(appId);

    auto appIter = internshipApplications.find(appId);
    auto termIter = internshipTerminations.find(appId);

    if (termIter == internshipTerminations.end() ||
        !termIter->second || !termIter->second.get() ||
        termIter->second->studentId != studentId)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    if (appIter == internshipApplications.end() ||
        !appIter->second || !appIter->second.get() ||
        appIter->second->studentId != studentId)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    if (!termIter->second->internshipLogbook)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::INTERNSHIP_BOOK_NOT_SUBMITTED);

    if (!termIter->second->engineerFile)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::ENGINEER_DOC_NOT_SUBMITTED);

    if (!termIter->second->signatures)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::SIGNATURES_INCOMPLETE);

    if (!termIter->second->insurance)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::INSURANCE_NOT_ELIGIBLE);

    /* Student should only be sending APPLICATION_APPROVED or ENDING_RETURNED status of applications */
    if (!(appIter->second->status == InternshipApplicationStatus::APPLICATION_APPROVED ||
          appIter->second->status == InternshipApplicationStatus::ENDING_RETURNED))
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    appIter->second->status = InternshipApplicationStatus::ENDING_PENDING;
    appIter->second->rejectionReason = "";

    /* Save applications for changes above */
    SaveAllInternshipApplications();
}

void InternshipManager::ApproveInternshipTermination(InternshipId appId) const
{
    /*
        NOTE: Approving a termination and reviewing it are separated logics,
        and don't have to be called sequentially
    */

    /* DIAGNOSTICS are not initialized in this method, so any DIAGNOSTIC_ADD will throw */

    if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() ||
        !SessionManager::GetInstance().GetLoggedInCommissionMember())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);

    LoadInternshipTerminationFromFile(appId);

    /* Existency check */
    auto termIter = internshipTerminations.find(appId);

    if (termIter == internshipTerminations.end() || !termIter->second || !termIter->second.get())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    auto appIter = internshipApplications.find(appId);

    if (appIter == internshipApplications.end() || !appIter->second || !appIter->second.get())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    /* Student Id check */
    if (termIter->second->studentId != appIter->second->studentId)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    /* Only termination pending type of application can be approved */
    if (appIter->second->status != InternshipApplicationStatus::ENDING_PENDING)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    /* Approve the application */
    appIter->second->status = InternshipApplicationStatus::ENDING_APPROVED;
    appIter->second->rejectionReason = "";

    /* Save applications for changes above */
    SaveAllInternshipApplications();
}

void InternshipManager::ReturnInternshipTermination(InternshipId appId, const std::string &rejectionReason) const
{
    /* DIAGNOSTICS are not initialized in this method, so any DIAGNOSTIC_ADD will throw */

    if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() ||
        !SessionManager::GetInstance().GetLoggedInCommissionMember())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);

    LoadInternshipTerminationFromFile(appId);

    /* Existency check */
    auto termIter = internshipTerminations.find(appId);

    if (termIter == internshipTerminations.end() || !termIter->second || !termIter->second.get())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    auto appIter = internshipApplications.find(appId);

    if (appIter == internshipApplications.end() || !appIter->second || !appIter->second.get())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    /* Student Id check */
    if (termIter->second->studentId != appIter->second->studentId)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    /* Only termination pending type of application can be returned */
    if (appIter->second->status != InternshipApplicationStatus::ENDING_PENDING)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    /* Return the application */
    appIter->second->status = InternshipApplicationStatus::ENDING_RETURNED;
    appIter->second->rejectionReason = rejectionReason;

    /* Save applications for changes above */
    SaveAllInternshipApplications();
}

void InternshipManager::ReviewInternship(
    InternshipId internshipId,
    const InternshipReviewInputData& reviewInputData)
{
    if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() ||
        !SessionManager::GetInstance().GetLoggedInCommissionMember())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);

    /* Check inputs */
    CheckEmptyInputsForInternshipReview(reviewInputData);

    /* Get all data, check them and create the review */
    LoadInternshipTerminationFromFile(internshipId);

    /* Existency check */
    auto termIter = internshipTerminations.find(internshipId);

    if (termIter == internshipTerminations.end() || !termIter->second || !termIter->second.get())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    auto appIter = internshipApplications.find(internshipId);

    if (appIter == internshipApplications.end() || !appIter->second || !appIter->second.get())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    /* Student Id check */
    if (termIter->second->studentId != appIter->second->studentId)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    /* Only termination pending type of application can be returned */
    if (appIter->second->status != InternshipApplicationStatus::ENDING_APPROVED)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    /* Check validity of inputs */
    bool isValid = (reviewInputData.projectScore >= 0 && reviewInputData.projectScore <= 100) &&
                   (reviewInputData.designScore >= 0 && reviewInputData.designScore <= 100) &&
                   (reviewInputData.presentationScore >= 0 && reviewInputData.presentationScore <= 100) &&
                   (reviewInputData.contentScore >= 0 && reviewInputData.contentScore <= 100) &&
                   (reviewInputData.interviewScore >= 0 && reviewInputData.interviewScore <= 100);

    if (!isValid)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::BAD_INPUT);

    /* Get additional data */
    double firmScore = termIter->second->firmScore;
    unsigned int actualInternshipDays = termIter->second->actualInternshipDays;
    unsigned int requestedInternshipDays = appIter->second->requestedDays;
    unsigned int calculatedInternshipDays = appIter->second->calculatedWorkDays; // Calculated and approved day count must be the same

    /*
        Calculate the acceptedDays and totalScore
        Returns an InternshipCalculationResult which has them
    */
    InternshipCalculationResult calculationResult =
        InternshipResultCalculator::CalculateInternshipResultFromScoresAndDays(reviewInputData.projectScore,
                                                                               reviewInputData.designScore,
                                                                               reviewInputData.presentationScore,
                                                                               reviewInputData.contentScore,
                                                                               reviewInputData.interviewScore,
                                                                               firmScore,
                                                                               actualInternshipDays,
                                                                               requestedInternshipDays,
                                                                               calculatedInternshipDays);

    /* Create review object */
    std::unique_ptr<InternshipReview> review(new InternshipReview(internshipId,
                                                                  appIter->second->studentId,
                                                                  reviewInputData.projectScore,
                                                                  reviewInputData.designScore,
                                                                  reviewInputData.presentationScore,
                                                                  reviewInputData.contentScore,
                                                                  reviewInputData.interviewScore,
                                                                  firmScore, // Firm score comes from the termination data
                                                                  calculationResult.totalScore,
                                                                  calculationResult.acceptedDays));

    internshipReviews.emplace(review->GetInternshipId(), std::move(review));

    /* Get student data for the result object */
    StudentData studentData = DataGetter::GetStudentFromId(termIter->second->studentId);

    /* Create result object */
    std::unique_ptr<InternshipResult> result(new InternshipResult(internshipId,
                                                                  appIter->second->studentId,
                                                                  studentData.studentFirstName,
                                                                  studentData.studentLastName,
                                                                  appIter->second->firmName,
                                                                  appIter->second->requestedDays,
                                                                  appIter->second->calculatedWorkDays,
                                                                  termIter->second->actualInternshipDays,
                                                                  calculationResult.acceptedDays));

    internshipResults.emplace(result->GetInternshipId(), std::move(result));

    /* Update state of the application */
    appIter->second->status = InternshipApplicationStatus::REVIEWED;

    /* Save applications, reviews and results for changes above */
    SaveAllInternshipData();
}

std::vector<InternshipReviewListData> InternshipManager::GetAllApprovedTerminations() const
{
    if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() ||
        !SessionManager::GetInstance().GetLoggedInCommissionMember())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);

    std::vector<InternshipReviewListData> data;

    for (const auto &[id, application] : internshipApplications)
    {
        if (!application || application->status != InternshipApplicationStatus::ENDING_APPROVED)
            continue;

        /* Get student name and insert it into title of data to be respond */
        StudentData student = DataGetter::GetStudentFromId(application->studentId);

        if (student.studentId == -1)
        {
            // Send the data with a student could not get indicator
            data.push_back({"_STUDENT_NOT_FOUND_", id});
        }
        else
        {
            data.push_back({student.studentFirstName + " " + student.studentLastName, id});
        }
    }

    return data;
}

std::vector<InternshipTerminationListData> InternshipManager::GetAllPendingTerminations() const
{
    if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() ||
        !SessionManager::GetInstance().GetLoggedInCommissionMember())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);

    std::vector<InternshipTerminationListData> data;

    for (const auto &[id, application] : internshipApplications)
    {
        if (!application || application->status != InternshipApplicationStatus::ENDING_PENDING)
            continue;

        /* Get student name and insert it into title of data to be respond */
        StudentData student = DataGetter::GetStudentFromId(application->studentId);

        if (student.studentId == -1)
        {
            // Send the data with a student could not get indicator
            data.push_back({"_STUDENT_NOT_FOUND_", id});
        }
        else
        {
            data.push_back({student.studentFirstName + " " + student.studentLastName, id});
        }
    }

    return data;
}

std::vector<InternshipResultListData> InternshipManager::GetAllReviewedInternships() const
{
    if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() ||
        !SessionManager::GetInstance().GetLoggedInCommissionMember())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);

    std::vector<InternshipResultListData> data;

    for (const auto &[id, application] : internshipApplications)
    {
        if (!application || application->status != InternshipApplicationStatus::REVIEWED)
            continue;

        /* Get student name and insert it into title of data to be respond */
        StudentData student = DataGetter::GetStudentFromId(application->studentId);

        if (student.studentId == -1)
        {
            // Send the data with a student could not get indicator
            data.push_back({"_STUDENT_NOT_FOUND_", id});
        }
        else
        {
            data.push_back({student.studentFirstName + " " + student.studentLastName, id});
        }
    }

    return data;
}

TestResult InternshipManager::TestInternshipApplicationInputsForCreating(const InternshipApplicationInputData& applicationInputData)
{
    /* Local error list for this request, ScopeGuard prevents the dangling pointer */
    DIAGNOSTIC_INIT(InternshipManagerErrorCodes, errorCollector);

    /* Local warning list */
    DIAGNOSTIC_INIT(InternshipManagerWarningCodes, warningCollector);

    DIAGNOSTIC_DEFINE_BEGIN();

    // The first check is the session, we can initially return if there is no proper session
    if (!SessionManager::GetInstance().HasLoggedInAsStudent() || !SessionManager::GetInstance().GetLoggedInStudent())
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);
        DIAGNOSTIC_TERMINATE();
    }

    Date applicationDate;

    int calculatedWorkdays = -1;

    try
    {
        calculatedWorkdays = WorkdayCalculator::CalculateWorkdayCountBetweenDates(applicationInputData.internshipStart, applicationInputData.internshipEnd, !applicationInputData.saturdayWorkStatus);
    }
    catch (const std::exception &e)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::INVALID_DATE_RANGE);
    }

    // After run, a list of error will be able to get via the local error collector
    CheckForInternshipApplicationInputsForCreating(applicationInputData, applicationDate, calculatedWorkdays);

    DIAGNOSTIC_DEFINE_END();

    return TestResult{
        DIAGNOSTIC_GET(errorCollector),
        DIAGNOSTIC_GET(warningCollector)};
}

TestResult InternshipManager::TestInternshipApplicationInputsForUpdating(
    InternshipId applicationIdToUpdate,
    const InternshipApplicationInputData& applicationInputData)
{
    /* Local error list for this request, ScopeGuard prevents the dangling pointer */
    DIAGNOSTIC_INIT(InternshipManagerErrorCodes, errorCollector);

    /* Local warning list */
    DIAGNOSTIC_INIT(InternshipManagerWarningCodes, warningCollector);

    DIAGNOSTIC_DEFINE_BEGIN();

    StudentId studentID = -1;
    try
    {
        studentID = GetStudentIdFromSession();
    }
    catch (InternshipManagerErrorCodes error)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);
        DIAGNOSTIC_TERMINATE();
    }

    auto iter = internshipApplications.find(applicationIdToUpdate);
    // Check if the logged in user created this application
    if (iter == internshipApplications.end() ||
        !iter->second || !iter->second.get() ||
        iter->second->studentId != studentID ||
        iter->second->status != InternshipApplicationStatus::APPLICATION_RETURNED)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);
        DIAGNOSTIC_TERMINATE();
    }

    int calculatedWorkdays = -1;

    try
    {
        calculatedWorkdays = WorkdayCalculator::CalculateWorkdayCountBetweenDates(applicationInputData.internshipStart, applicationInputData.internshipEnd, !applicationInputData.saturdayWorkStatus);
    }
    catch (const std::exception &e)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::INVALID_DATE_RANGE);
    }

    CheckForInternshipApplicationInputsForUpdating(applicationInputData, calculatedWorkdays);

    DIAGNOSTIC_DEFINE_END();

    return TestResult{
        DIAGNOSTIC_GET(errorCollector),
        DIAGNOSTIC_GET(warningCollector)};
}

TestResult InternshipManager::TestInternshipTermination(InternshipId applicationId)
{
    /* Local error list for this request, ScopeGuard prevents the dangling pointer */
    DIAGNOSTIC_INIT(InternshipManagerErrorCodes, errorCollector);

    /* Local warning list */
    DIAGNOSTIC_INIT(InternshipManagerWarningCodes, warningCollector);

    DIAGNOSTIC_DEFINE_BEGIN();

    StudentId studentId = GetStudentIdFromSession();

    LoadInternshipTerminationFromFile(applicationId);

    auto termIter = internshipTerminations.find(applicationId);
    if (termIter == internshipTerminations.end() ||
        !termIter->second || !termIter->second.get() ||
        termIter->second->studentId != studentId)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);
        DIAGNOSTIC_TERMINATE();
    }

    auto appIter = internshipApplications.find(applicationId);
    if (appIter == internshipApplications.end() ||
        !appIter->second || !appIter->second.get() ||
        appIter->second->studentId != studentId)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);
        DIAGNOSTIC_TERMINATE();
    }

    if (!termIter->second->internshipLogbook)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::INTERNSHIP_BOOK_NOT_SUBMITTED);

    if (!termIter->second->engineerFile)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::ENGINEER_DOC_NOT_SUBMITTED);

    if (!termIter->second->signatures)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::SIGNATURES_INCOMPLETE);

    if (!termIter->second->insurance)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::INSURANCE_NOT_ELIGIBLE);

    /*
        Calculated days must equal to requested days while applying,
        so we do not calculate it one more time, just use requested days
    */
    if (termIter->second->actualInternshipDays != appIter->second->requestedDays)
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::NOT_EQUAL_INTERNSHIP_DAYS);

    DIAGNOSTIC_DEFINE_END(); // Will jump after termination

    return TestResult{
        DIAGNOSTIC_GET(errorCollector),
        DIAGNOSTIC_GET(warningCollector)};
}

void InternshipManager::ApproveInternshipApplication(InternshipId appId) const
{
    if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() ||
        !SessionManager::GetInstance().GetLoggedInCommissionMember())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);

    auto iter = internshipApplications.find(appId);

    if (iter == internshipApplications.end() || !iter->second || !iter->second.get())
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    if (iter->second->status != InternshipApplicationStatus::APPLICATION_PENDING)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::NOTFOUND404);

    iter->second->status = InternshipApplicationStatus::APPLICATION_APPROVED;
    iter->second->rejectionReason = "";

    /* Save applications for changes above */
    SaveAllInternshipApplications();
}

InternshipManager::InternshipManager()
{
    /* Initialize pointers */
    errorCollector = nullptr;
    warningCollector = nullptr;

    /*
        Here, the class loads all the internship applications, end requests, etc...,
        We are loading all data from files,
        so it is the efficient way to store them in the ram
    */

    LoadAllInternshipApplications();
    LoadAllInternshipReviews();
    LoadAllInternshipResults();
}

InternshipManager::~InternshipManager()
{
    SaveAllInternshipData();
}

void InternshipManager::LoadAllInternshipApplications()
{
    FileHandler handler(APPLICATIONS_LOAD_PATH, "=", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return;

    /* This sequence requires the input file guarantee, last line of file is empty line */
    while (!handler.IsEndOfFile() && !handler.IsNextReadLineEmpty())
    {
        /* Create the internship application, after that, use all data until reaching empty line */
        std::unique_ptr<InternshipApplication> internshipApplication(new InternshipApplication(handler));

        internshipApplications.insert({internshipApplication->GetApplicationId(), std::move(internshipApplication)});
    }
}

void InternshipManager::LoadAllInternshipReviews()
{
    FileHandler handler(REVIEWS_LOAD_PATH, "=", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return;

    /* This sequence requires the input file guarantee, last line of file is empty line */
    while (!handler.IsEndOfFile() && !handler.IsNextReadLineEmpty())
    {
        /* Create the internship application, after that, use all data until reaching empty line */
        std::unique_ptr<InternshipReview> internshipReview(new InternshipReview(handler));

        internshipReviews.insert({internshipReview->GetInternshipId(), std::move(internshipReview)});
    }
}

void InternshipManager::LoadAllInternshipResults()
{
    FileHandler handler(RESULTS_LOAD_PATH, "=", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return;

    /* This sequence requires the input file guarantee, last line of file is empty line */
    while (!handler.IsEndOfFile() && !handler.IsNextReadLineEmpty())
    {
        /* Create the internship application, after that, use all data until reaching empty line */
        std::unique_ptr<InternshipResult> internshipResult(new InternshipResult(handler));

        internshipResults.insert({internshipResult->GetInternshipId(), std::move(internshipResult)});
    }
}

void InternshipManager::SaveAllInternshipApplications() const
{
    EnsureSaveFolder();

    FileHandler handler(APPLICATIONS_SAVE_PATH, "=", FileHandlerMode::WRITE);

    if (!handler.IsOpen())
        throw std::runtime_error("could not open saving file");

    for (auto iter = internshipApplications.begin(); iter != internshipApplications.end(); ++iter)
    {
        const auto& application = iter->second;

        application->SaveDataToFile(handler);

        if (std::next(iter) != internshipApplications.end())
            handler.MoveToNextLine();
    }
}

void InternshipManager::SaveAllInternshipReviews() const
{
    EnsureSaveFolder();

    FileHandler handler(REVIEWS_SAVE_PATH, "=", FileHandlerMode::WRITE);

    if (!handler.IsOpen())
        throw std::runtime_error("could not open saving file");

    for (auto iter = internshipReviews.begin(); iter != internshipReviews.end(); ++iter)
    {
        const auto& review = iter->second;

        review->SaveDataToFile(handler);

        if (std::next(iter) != internshipReviews.end())
            handler.MoveToNextLine();
    }
}

void InternshipManager::SaveAllInternshipResults() const
{
    EnsureSaveFolder();

    FileHandler handler(RESULTS_SAVE_PATH, "=", FileHandlerMode::WRITE);

    if (!handler.IsOpen())
        throw std::runtime_error("could not open saving file");

    for (auto iter = internshipResults.begin(); iter != internshipResults.end(); ++iter)
    {
        const auto& result = iter->second;

        result->SaveDataToFile(handler);

        if (std::next(iter) != internshipResults.end())
            handler.MoveToNextLine();
    }
}

void InternshipManager::SaveAllInternshipData() const
{
    SaveAllInternshipApplications();
    SaveAllInternshipReviews();
    SaveAllInternshipResults();
}

void InternshipManager::EnsureSaveFolder() const
{
    if (std::filesystem::exists(SAVE_FOLDER))
        return;

    std::filesystem::create_directory(SAVE_FOLDER);
}

void InternshipManager::LoadInternshipTerminationFromFile(InternshipId internshipId) const
{
    /* Get the file name for termination */
    std::string terminationFileName = TERMINATIONS_LOAD_PATH(internshipId);

    /* This file contains data for only this termination */
    FileHandler handler(terminationFileName, "=", FileHandlerMode::READ);
    if (!handler.IsOpen()) {
        if (internshipTerminations.find(internshipId) != internshipTerminations.end())
            internshipTerminations.erase(internshipId); // Delete from cache if the does not exist

        return; // We can return here because the errors are handled with cache (internshipTerminations
    }

    std::unique_ptr<InternshipTermination> internshipTermination(new InternshipTermination(handler));

    internshipTerminations.insert({ internshipTermination->GetInternshipId(), std::move(internshipTermination) });
}

InternshipId InternshipManager::GenerateUniqueApplicationId() const
{
    InternshipId currentTest = 1001;

    while (internshipApplications.find(currentTest) != internshipApplications.end())
        currentTest++;

    return currentTest;
}

StudentId InternshipManager::GetStudentIdFromSession() const
{
    if (!SessionManager::GetInstance().HasLoggedInAsStudent())
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);
        DIAGNOSTIC_TERMINATE();
    }

    const Student *student = SessionManager::GetInstance().GetLoggedInStudent();

    if (!student)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);
        DIAGNOSTIC_TERMINATE();
    }

    StudentId studentId = student->GetStudentId();
    return studentId;
}

int InternshipManager::GetStudentSemesterCountFromSession() const
{
    if (!SessionManager::GetInstance().HasLoggedInAsStudent())
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);
        DIAGNOSTIC_TERMINATE();
    }

    const Student *student = SessionManager::GetInstance().GetLoggedInStudent();
    if (!student)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);
        DIAGNOSTIC_TERMINATE();
    }

    int semesterCount = student->GetSemesterCount();
    return semesterCount;
}

std::string InternshipManager::GetMajorFromSession() const
{
    if (!SessionManager::GetInstance().HasLoggedInAsStudent())
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);
        DIAGNOSTIC_TERMINATE();
    }

    const Student *student = SessionManager::GetInstance().GetLoggedInStudent();
    if (!student)
    {
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::UNAUTHORIZED);
        DIAGNOSTIC_TERMINATE();
    }

    std::string major = student->GetMajor();
    return major;
}

InternshipApplicationData InternshipManager::LoadInternshipApplicationData(InternshipApplication *app) const
{
    if (!app)
        return {};

    InternshipApplicationData data = app->GetData();
    StudentData studentData = DataGetter::GetStudentFromId(data.studentId);

    /* If the manager could not get the student data, return the data without giving the student full name */
    data.studentData = studentData;

    return data;
}

void InternshipManager::CheckForInternshipApplicationInputsForCreating(const InternshipApplicationInputData &data, const Date &applicationDate, int calculatedWorkdays)
{
    /* Checks only the creating fields */
    if (!applicationDate.IsBeforeOf(data.internshipStart) || applicationDate.GetDayDifferenceBetween(data.internshipStart) < 20)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::MIN_20_DAYS_NOTICE_UNMET);

    CheckForInternshipApplicationInputsForGeneralFields(data, calculatedWorkdays);
}

void InternshipManager::CheckForInternshipApplicationInputsForUpdating(const InternshipApplicationInputData &data, int calculatedWorkdays)
{
    CheckForInternshipApplicationInputsForGeneralFields(data, calculatedWorkdays);
}

void InternshipManager::CheckForInternshipApplicationInputsForGeneralFields(const InternshipApplicationInputData &data, int calculatedWorkdays)
{
    /* Check the general fields (both updating and creating checks them) */
    if (calculatedWorkdays != data.requestedDays)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::CALCULATED_DAYS_UNEVEN);

    int semesterCount = GetStudentSemesterCountFromSession();

    if (semesterCount < 4)
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::DEGREE_NOT_FINISHED);

    if (calculatedWorkdays != -1)
    {
        if (calculatedWorkdays < 10)
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::MINIMUM_10_DAYS_UNMET);

        if (data.internshipStart.IsAfterOrSameAs(data.internshipEnd)) // If calculatedWorkdays is -1, we have already been added this error, because it has not been changed
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::INVALID_DATE_RANGE);
    }

    CheckFirmAllowed(data, calculatedWorkdays); // Throws an error code if the check fails

    if (SemesterHandler::CheckIfDatesInSemester(data.internshipStart, data.internshipEnd))
    {
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::TERM_TIME_INTERNSHIP_DETECTED);
    }

    CheckEmptyInputsForInternshipApplication(data);

    /*
        NOTE: Bu TODO tamamlandı ama geliştirme yolunu anlattığı için silmeyeceğim

        TODO: (Yapılacak kontroller) (buraya daha eklerim belki)

        * Eklenecekler:
        - İş yeri kontrol edilecek ve maks 40 gün izin verilecek (arge de 60 güne çıkacak)
        - Öğrencinin 60 gün zorunlu stajı (bunun maks değer olup olmadığını bilmiyorum)
        - Pazar günleri iş günü olarak sayılmıyor
        - Cumartesi çalışma kontrol ediliyor
        - Resmi tatiller kontrol ediliyor
        - Staj yeri kontrolü (bunun için yetkili kişinin ünvanı kullanılacak,
            seçenekler belli olduğundan kullanıcının yazı yazmasını engellemek yerine seçenek seçme sistemi eklenebilir)
        - Stajın yapıldığı tarih dönem içinde olmayacak (burada bize dönem tarihleri verilmemiş,
            ek olarak istisna tanımlanabilmesi gerekiyorsa bunun sadece belirtilmesi gerekiyor sanırım,
            yani bir hata dönmek yerine başvuru oluşturulmasına izin verip kontrolü komisyona bırakabiliriz)

        * 2. Eklemeler:
        - Burada bir kontrol sırası olacak - hızlı olan kontroller önce
        - Bazı ek hata kodları eklememiz gerekebilir
        - Bazı hata kodları da gereksiz sanırım

        * 3. Eklemeler:
        - Buraya bazı değerlerin kontrol edilmesi gerekirken eğer karşılamıyorsa
            uyarı çıkartarak başvurunun oluşturulmasına izin verilmesi gerekiyor (sanırım).
            Bunun için error codes yanına warning leri de tutabileceğimiz bir warning codes eklenebilir,
            fakat throw etmek sorun oluşturacaktır, çünkü sadece tek bir warning throw edilebilir,
            bir throw listesi oluşturup bunu throw edebiliriz. eğer empty değilse throw liste deriz
            sonra bu listedeki tüm hataları veya uyarıları gösterebiliriz,
            ek olarak yeni bir fonksiyon ekleyip göndermeden önce test ettirip uyarılar varsa daha
            create e gelmeden kullanıcıya gösterebiliriz, bu da bize daha iyi bir ui verir.
            Fakat şu sıkıntıları var, biz daha önce hep tek uyarı ya da hata gönderdik,
            bunu yaparsak throwing mekanizmasından vazgeçmemiz gerekiyor. Parametre temelli listeye geçebiliriz belki
            aslında throwing mekanizmasını arkaplanda kendisi listeye ekleyen bir sistem yapsak güzel olabilir.
            sanırım yapılabilir.......
            Buraya nedeni olmayan error 418 yazcam. (𐂃 bu adamın kafa baya iyi 𐂃)
            Test fonksiyonunu ise kullanıcı tarafında öncelikle çağırıp bir sorun varmı diye döneceğiz.

        - Bazı kontrollerin sanırım derecelendirme de de uygulanması gerekecek, ama şuan için düşünmeye gerek yok

        * 4.Eklemeler:
        (Buraya şu andan itibaren eklenecek kontrolleri yazıyorum.)
        - Aynı iş yerinde max 40 gün (arge 60 gün) (buna bir warning sistemi yapıp yinede oluşturmaya onay verebiliriz.)
            Buradaki kontrolü ne ile yapacağımıza karar vermemiz lazım, değerlendirilen stajlar üzerinden yapabiliriz.
            Tabi bu defa kullanıcının sonraki değerlendirmelerinde bunu kullanmamız gerekebilir.
            60 gün sınırını da böyle çözeriz, yani bu sistemde kullanıcının ilk 60 günü kurallara uygunsa zorunlu staj olarak hesaplanır.
            Uygulamada zaten stajın zorunluluğu ayrımı yok.
            Kullanıcı stajı oluştururken eğer başvuru ile birlikte 60 günü geçiyorsa bir uyarı çıkartılır.
            Ya da:
            Bir başvuru sadece 40 ya da 60 gün max olabilecek (Bu bir başvuru için). - Tamam
            Kurumun toplamıda hesaplanacak.
        - Staj yeri kontrolünü sanıyorumki yetkili mühendisin unvanını kontrol ederek yapacağız.
            (Öğrencinin majör bilgisi ne işe yarayacak bilmiyorum çözemedim xd.) (biladerim mühendislik okuyan adam yemek şirketinde çalışsa stajının kabul olmayacağını bilmiyor fahh)
        - Stajın talep edilme tarihlerinin dönem içine denk gelmemesi.
            Bu konuda dönem başlangıcı ile bitişini nasıl tutacağız onu düşünmeliyiz,
            ama ek olarak istisna yapılabilmelidir diyor.
            Bu yüzden acaba oluşturmaya izin versek kontrolü staj komisyonuna bağlasak daha sürdürülebilir bir sistem olur gibi.
            Ya da biz ek dosya doluşturup dönem başlangıcı ile bitişlerini tutacağız.

        * 5.Eklemeler:
        - Staj yeri kontrolü ile stajın aralığının uygunluğu kontrolleri tamam.

        (Sadece)
        - Kullanıcı stajı oluştururken eğer başvuru ile birlikte 60 günü geçiyorsa bir uyarı çıkartılacak. -> SONRA
        - Aynı iş yerinde çalışma sınırları tüm stajlar gözetilerek hesaplanacak. -> SONRA
            Bunun için değerlendirilen stajlara ihtiyacımız var.

         𐀀𐀂𐀦 𐀁𐀼 𐀃𐀺 𐂅𐂅𐂅𐂅

        * Buradakilerin hepsi yazıldı.

        * Projenin ana kısmı bitti, bundan sonra polishing ve varsa bugfixing
    */
}

void InternshipManager::CheckFirmAllowed(const InternshipApplicationInputData &data, int calculatedWorkdays)
{
    /* NOTE: This function only checks the names of the firms */
    /* NOTE II: This function only checks the reviewed amount of internship workdays */
    /* NOTE 20... ??? */

    StudentId studentId = GetStudentIdFromSession();
    std::string firmToWork = data.firmName;

    /* Check if the given authorized person title is qualified for internship */
    if (!RoleHandler::IsQualified(studentId, data.authorizedPersonTitle))
    {
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::MISSING_QUALIFIED_ENGINEER);
    }

    /* Prevent unsigned int limits */
    if (calculatedWorkdays <= 0)
        return;

    /*
        For handing multi internship company day limits,
        we will use firm name for key
    */
    unsigned int companyTotalDays = 0;

    /* For handling total number of days for being internshipped */
    unsigned int totalInternshipDays = 0;

    /* For each all internships of the student, calculate total days for this firm */
    for (const auto &[id, app] : internshipApplications)
    {
        /* We will use the reviews for calculating total days for firms */
        if (app->studentId != studentId)
            continue;

        if (app->status != InternshipApplicationStatus::REVIEWED)
            continue;

        auto reviewIter = internshipReviews.find(app->id);

        if (reviewIter == internshipReviews.end())
            continue;

        if (!reviewIter->second || !reviewIter->second.get())
            continue;

        if (reviewIter->second->studentId != app->studentId)
            continue;

        totalInternshipDays += reviewIter->second->acceptedDays; // All firms

        if (app->firmName != data.firmName)
            continue;

        companyTotalDays += reviewIter->second->acceptedDays; // Input firm
    }

    /* 1- Check for only this application */
    /* 2- Check for calculated total days for this firm */
    /* (previousTotal + current >) */
    if (data.rdActivityStatus)
    {
        /* R&D -> 60 days allowed */

        if (calculatedWorkdays > 60)
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::RND_COMPANY_60_DAYS_EXCEEDED);
        else if ((companyTotalDays + calculatedWorkdays) > 60)
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::RND_COMPANY_60_DAYS_EXCEEDED);
    }
    else
    {
        /* Regular -> 40 days allowed */

        if (calculatedWorkdays > 40)
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::SAME_COMPANY_40_DAYS_EXCEEDED);
        else if ((companyTotalDays + calculatedWorkdays) > 40)
            DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::SAME_COMPANY_40_DAYS_EXCEEDED);
    }

    /* Check for the number of internship days for this student */
    if ((totalInternshipDays + calculatedWorkdays) > 60)
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::MAXIMUM_60_DAYS_EXCEEDED);
}

void InternshipManager::CheckEmptyInputsForInternshipApplication(const InternshipApplicationInputData& data)
{
    /* Checks for fields for emptiness */

    // std::string
    if (Util::IsBlank(data.firmName))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_FIRM_NAME);

    if (Util::IsBlank(data.firmAddress))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_FIRM_ADDRESS);

    if (Util::IsBlank(data.serviceField))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_SERVICE_FIELD);

    if (Util::IsBlank(data.email))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_EMAIL);

    if (Util::IsBlank(data.website))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_WEBSITE);

    if (Util::IsBlank(data.authorizedPersonFullname))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_AUTHORIZED_PERSON_FULLNAME);

    if (Util::IsBlank(data.authorizedPersonDuty))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_AUTHORIZED_PERSON_DUTY);

    if (Util::IsBlank(data.authorizedPersonEmail))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_AUTHORIZED_PERSON_EMAIL);

    if (Util::IsBlank(data.authorizedPersonTitle))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_AUTHORIZED_PERSON_TITLE);

    // PhoneNumber
    if (Util::IsBlank(data.phoneNumber.GetNumber()))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::EMPTY_PHONE_NUMBER);

    // Date
    if (Util::IsBlank(data.internshipStart.GetDateFormatted()))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::INVALID_INTERNSHIP_START);

    if (Util::IsBlank(data.internshipEnd.GetDateFormatted()))
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::INVALID_INTERNSHIP_END);

    // int
    if (data.requestedDays <= 0)
        DIAGNOSTIC_ADD(warningCollector, InternshipManagerWarningCodes::INVALID_REQUESTED_DAYS);
}

void InternshipManager::CheckEmptyInputsForInternshipReview(const InternshipReviewInputData& data)
{
    std::function<bool(double)>isValidScore =
        [](double score)
        {
            return score >= 0.0 && score <= 100.0;
        };

    if (!(isValidScore(data.projectScore) &&
        isValidScore(data.designScore) &&
        isValidScore(data.presentationScore) &&
        isValidScore(data.contentScore) &&
        isValidScore(data.interviewScore)))
        DIAGNOSTIC_ADD(errorCollector, InternshipManagerErrorCodes::BAD_INPUT);
}
