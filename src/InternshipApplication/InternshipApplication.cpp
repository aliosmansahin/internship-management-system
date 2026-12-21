#include "InternshipApplication.h"

#include "ApplicationStatusString.h"

InternshipApplication::InternshipApplication(
    InternshipId id,
    StudentId studentId,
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
    const Date &applicationDate,
    const Date &internshipStart,
    const Date &internshipEnd,
    int requestedDays,
    int calculatedWorkDays) : id(id),
                              status(InternshipApplicationStatus::APPLICATION_PENDING),
                              studentId(studentId),
                              firmName(firmName),
                              firmAddress(firmAddress),
                              serviceField(serviceField),
                              phoneNumber(phoneNumber),
                              email(email),
                              website(website),
                              authorizedPersonFullname(authorizedPersonFullname),
                              authorizedPersonDuty(authorizedPersonDuty),
                              authorizedPersonEmail(authorizedPersonEmail),
                              authorizedPersonTitle(authorizedPersonTitle),
                              rdActivityStatus(rdActivityStatus),
                              saturdayWorkStatus(saturdayWorkStatus),
                              applicationDate(applicationDate),
                              internshipStart(internshipStart),
                              internshipEnd(internshipEnd),
                              requestedDays(requestedDays),
                              calculatedWorkDays(calculatedWorkDays)
{
}

InternshipApplication::InternshipApplication(FileHandler &handler)
{
    do
    {
        std::string key = handler.ReadNext<std::string>();

        if (handler.IsLastReadLineEmpty())
            break;

        /* key-value sequence */
        if (key == "basvuruNo")
            id = handler.ReadNext<InternshipId>();
        else if (key == "ogrenciNo")
            studentId = handler.ReadNext<StudentId>();
        else if (key == "kurumAdi")
            firmName = handler.ReadNext<std::string>();
        else if (key == "kurumAdresi")
            firmAddress = handler.ReadNext<std::string>();
        else if (key == "uretimHizmetAlani")
            serviceField = handler.ReadNext<std::string>();
        else if (key == "telefon")
            phoneNumber = handler.ReadNext<PhoneNumber>();
        else if (key == "eposta")
            email = handler.ReadNext<std::string>();
        else if (key == "web")
            website = handler.ReadNext<std::string>();
        else if (key == "yetkiliAdSoyad")
            authorizedPersonFullname = handler.ReadNext<std::string>();
        else if (key == "yetkiliGorevUnvan")
            authorizedPersonDuty = handler.ReadNext<std::string>();
        else if (key == "yetkiliEposta")
            authorizedPersonEmail = handler.ReadNext<std::string>();
        else if (key == "muhendisUnvani")
            authorizedPersonTitle = handler.ReadNext<std::string>();
        else if (key == "arge")
            rdActivityStatus = handler.ReadNext<bool>();
        else if (key == "cumartesiCalisma")
            saturdayWorkStatus = handler.ReadNext<bool>();
        else if (key == "basvuruTarihi")
            applicationDate = handler.ReadNext<Date>();
        else if (key == "baslangicTarihi")
            internshipStart = handler.ReadNext<Date>();
        else if (key == "bitisTarihi")
            internshipEnd = handler.ReadNext<Date>();
        else if (key == "talepEdilenGun")
            requestedDays = handler.ReadNext<int>();
        else if (key == "hesaplananIsGunu")
            calculatedWorkDays = handler.ReadNext<int>();
        else if (key == "durum")
        {
            std::string statusStr = handler.ReadNext<std::string>();
            status = Convert::StringToApplicationStatus(statusStr);
        }
        else if (key == "iadeGerekcesi")
            rejectionReason = handler.ReadNext<std::string>();

    } while (!handler.IsLastReadLineEmpty() && !handler.IsEndOfFile());
}

void InternshipApplication::SaveDataToFile(FileHandler& handler) const
{
    /* Format: key=value */
    handler.WriteNext("basvuruNo");         handler.WriteNext(id);
    handler.WriteNext("ogrenciNo");         handler.WriteNext(studentId);
    handler.WriteNext("kurumAdi");          handler.WriteNext(firmName);
    handler.WriteNext("kurumAdresi");       handler.WriteNext(firmAddress);
    handler.WriteNext("uretimHizmetAlani"); handler.WriteNext(serviceField);
    handler.WriteNext("telefon");           handler.WriteNext(phoneNumber);
    handler.WriteNext("eposta");            handler.WriteNext(email);
    handler.WriteNext("web");               handler.WriteNext(website);
    handler.WriteNext("yetkiliAdSoyad");    handler.WriteNext(authorizedPersonFullname);
    handler.WriteNext("yetkiliGorevUnvan"); handler.WriteNext(authorizedPersonDuty);
    handler.WriteNext("yetkiliEposta");     handler.WriteNext(authorizedPersonEmail);
    handler.WriteNext("muhendisUnvani");    handler.WriteNext(authorizedPersonTitle);
    handler.WriteNext("arge");              handler.WriteNext(rdActivityStatus);
    handler.WriteNext("cumartesiCalisma");  handler.WriteNext(saturdayWorkStatus);
    handler.WriteNext("basvuruTarihi");     handler.WriteNext(applicationDate);
    handler.WriteNext("baslangicTarihi");   handler.WriteNext(internshipStart);
    handler.WriteNext("bitisTarihi");       handler.WriteNext(internshipEnd);
    handler.WriteNext("talepEdilenGun");    handler.WriteNext(requestedDays);
    handler.WriteNext("hesaplananIsGunu");  handler.WriteNext(calculatedWorkDays);
    handler.WriteNext("durum");             handler.WriteNext(Convert::ApplicationStatusToString(status));
    handler.WriteNext("iadeGerekcesi");     handler.WriteNext(rejectionReason);
}
