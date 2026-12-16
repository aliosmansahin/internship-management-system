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
      layoutScore(layoutScore),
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
    do
    {
        std::string key = handler.ReadNext<std::string>();

        if (handler.IsLastReadLineEmpty())
            break;

        if (key == "internshipId")
            internshipId = handler.ReadNext<InternshipId>();
        else if (key == "studentId")
            studentId = handler.ReadNext<StudentId>();
        else if (key == "projectScore")
            projectScore = handler.ReadNext<double>();
        else if (key == "layoutScore")
            layoutScore = handler.ReadNext<double>();
        else if (key == "presentationScore")
            presentationScore = handler.ReadNext<double>();
        else if (key == "contentScore")
            contentScore = handler.ReadNext<double>();
        else if (key == "interviewScore")
            interviewScore = handler.ReadNext<double>();
        else if (key == "firmScore")
            firmScore = handler.ReadNext<double>();
        else if (key == "totalScore")
            totalScore = handler.ReadNext<double>();
        else if (key == "acceptedDays")
            acceptedDays = handler.ReadNext<unsigned int>();

    } while (!handler.IsLastReadLineEmpty());
}
