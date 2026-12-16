#pragma once

#include "Types.h"

#include "FileHandler.h"

#include "InternshipReviewData.h"

class InternshipReview
{
public:
    InternshipReview() = delete;
    InternshipReview(InternshipId internshipId,
                     StudentId studentId,
                     double projectScore,
                     double layoutScore,
                     double presentationScore,
                     double contentScore,
                     double interviewScore,
                     double firmScore,
                     double totalScore,
                     unsigned int acceptedDays);

    InternshipReview(FileHandler &handler);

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
    double layoutScore;
    double presentationScore;
    double contentScore;
    double interviewScore;
    double firmScore;
    double totalScore;
    unsigned int acceptedDays;
};