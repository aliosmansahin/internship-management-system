#include "InternshipResult.h"

InternshipResult::InternshipResult(InternshipId internshipId,
                                   StudentId studentId,
                                   const std::string &firstName,
                                   const std::string &lastName,
                                   const std::string &firmName,
                                   unsigned int appliedDays,
                                   unsigned int calculatedDays,
                                   unsigned int actualDays,
                                   unsigned int acceptedDays)
    : internshipId(internshipId),
      studentId(studentId),
      firstName(firstName),
      lastName(lastName),
      firmName(firmName),
      appliedDays(appliedDays),
      calculatedDays(calculatedDays),
      actualDays(actualDays),
      acceptedDays(acceptedDays) {}

InternshipResult::InternshipResult(FileHandler &handler)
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
        else if (key == "ad")
            firstName = handler.ReadNext<std::string>();
        else if (key == "soyad")
            lastName = handler.ReadNext<std::string>();
        else if (key == "kurumAdi")
            firmName = handler.ReadNext<std::string>();
        else if (key == "basvurulanGun")
            appliedDays = handler.ReadNext<unsigned int>();
        else if (key == "hesaplananIsGunu")
            calculatedDays = handler.ReadNext<unsigned int>();
        else if (key == "fiiliStajGunu")
            actualDays = handler.ReadNext<unsigned int>();
        else if (key == "kabulEdilenGun")
            acceptedDays = handler.ReadNext<unsigned int>();
    } while (!handler.IsLastReadLineEmpty() && !handler.IsEndOfFile());
}

void InternshipResult::SaveDataToFile(FileHandler& handler) const
{
    handler.WriteNext("basvuruNo");         handler.WriteNext(internshipId);
    handler.WriteNext("ogrenciNo");         handler.WriteNext(studentId);
    handler.WriteNext("ad");                handler.WriteNext(firstName);
    handler.WriteNext("soyad");             handler.WriteNext(lastName);
    handler.WriteNext("kurumAdi");          handler.WriteNext(firmName);
    handler.WriteNext("basvurulanGun");     handler.WriteNext(appliedDays);
    handler.WriteNext("hesaplananIsGunu");  handler.WriteNext(calculatedDays);
    handler.WriteNext("fiiliStajGunu");     handler.WriteNext(actualDays);
    handler.WriteNext("kabulEdilenGun");    handler.WriteNext(acceptedDays);
}
