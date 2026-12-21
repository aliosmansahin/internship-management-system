#include "InternshipReview.h"

InternshipReview::InternshipReview(InternshipId internshipId,
                                   StudentId studentId,
                                   double projectScore,
                                   double designScore,
                                   double presentationScore,
                                   double contentScore,
                                   double interviewScore,
                                   double firmScore,
                                   double totalScore,
                                   unsigned int acceptedDays)
    : internshipId(internshipId),
      studentId(studentId),
      projectScore(projectScore),
      designScore(designScore),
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

        if (key == "basvuruNo")
            internshipId = handler.ReadNext<InternshipId>();
        else if (key == "ogrenciNo")
            studentId = handler.ReadNext<StudentId>();
        else if (key == "projePuani")
            projectScore = handler.ReadNext<double>();
        else if (key == "duzenPuani")
            designScore = handler.ReadNext<double>();
        else if (key == "sunumPuani")
            presentationScore = handler.ReadNext<double>();
        else if (key == "icerikPuani")
            contentScore = handler.ReadNext<double>();
        else if (key == "mulakatPuani")
            interviewScore = handler.ReadNext<double>();
        else if (key == "isYeriPuani")
            firmScore = handler.ReadNext<double>();
        else if (key == "toplamPuan")
            totalScore = handler.ReadNext<double>();
        else if (key == "kabulEdilenGun")
            acceptedDays = handler.ReadNext<unsigned int>();

    } while (!handler.IsLastReadLineEmpty() && !handler.IsEndOfFile());
}

void InternshipReview::SaveDataToFile(FileHandler& handler) const
{
        /* Format: key=value */
        handler.WriteNext("basvuruNo");       handler.WriteNext(internshipId);
        handler.WriteNext("ogrenciNo");       handler.WriteNext(studentId);
        handler.WriteNext("projePuani");      handler.WriteNext(projectScore);
        handler.WriteNext("duzenPuani");      handler.WriteNext(designScore);
        handler.WriteNext("sunumPuani");      handler.WriteNext(presentationScore);
        handler.WriteNext("icerikPuani");     handler.WriteNext(contentScore);
        handler.WriteNext("mulakatPuani");    handler.WriteNext(interviewScore);
        handler.WriteNext("isYeriPuani");     handler.WriteNext(firmScore);
        handler.WriteNext("toplamPuan");      handler.WriteNext(totalScore);
        handler.WriteNext("kabulEdilenGun");  handler.WriteNext(acceptedDays);;
}
