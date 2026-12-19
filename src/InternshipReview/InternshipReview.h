#pragma once

#include "Types.h"

#include "FileHandler.h"

#include "InternshipReviewData.h"

class InternshipReview
{
private:
    InternshipReview() = delete;
    InternshipReview(InternshipId internshipId,
                     StudentId studentId,
                     double projectScore,
                     double designScore,
                     double presentationScore,
                     double contentScore,
                     double interviewScore,
                     double firmScore,
                     double totalScore,
                     unsigned int acceptedDays);

    InternshipReview(FileHandler &handler);

private:
    void SaveDataToFile(FileHandler& handler) const;

private:
    InternshipReviewData GetData() const
    {
        return InternshipReviewData{internshipId, studentId, projectScore,
                                    designScore, presentationScore, contentScore,
                                    interviewScore, firmScore, totalScore, acceptedDays};
    }

public:
    InternshipId GetInternshipId() const { return internshipId; }

    friend class InternshipManager;

private:
    InternshipId internshipId;
    StudentId studentId;
    double projectScore;
    double designScore;
    double presentationScore;
    double contentScore;
    double interviewScore;
    double firmScore;
    double totalScore;
    unsigned int acceptedDays;
};