#include "InternshipReview.h"

InternshipReview::InternshipReview(InternshipId internshipId,
                                   StudentId studentId,
                                   double projectScore,
                                   double layoutScore,
                                   double presentationScore,
                                   double contentScore,
                                   double interviewScore,
                                   double firmScore,
                                   double totalScore,
                                   unsigned int acceptedDays)
    : internshipId(internshipId),
      studentId(studentId),
      projectScore(projectScore),
      designScore(layoutScore),
      presentationScore(presentationScore),
      contentScore(contentScore),
      interviewScore(interviewScore),
      firmScore(firmScore),
      totalScore(totalScore),
      acceptedDays(acceptedDays)
{
}

InternshipReview::InternshipReview(FileHandler &handler)
{
    /* TODO: Implement this */
}
