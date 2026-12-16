#pragma once

#include "Types.h"

struct InternshipReviewData
{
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