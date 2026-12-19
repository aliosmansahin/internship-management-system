#include "InternshipApplication.h"

#include <stdexcept>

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

            /*
                We could move this logic into internshipmanager
                but we would have to include the internshipmanager for only this one.
                So just keep there
            */
            if (statusStr == "BASVURU_BEKLIYOR")
                status = InternshipApplicationStatus::APPLICATION_PENDING;
            else if (statusStr == "BASVURU_IADE")
                status = InternshipApplicationStatus::APPLICATION_RETURNED;
            else if (statusStr == "BASVURU_ONAYLANDI")
                status = InternshipApplicationStatus::APPLICATION_APPROVED;
            else if (statusStr == "SONLANDIRMA_BEKLIYOR")
                status = InternshipApplicationStatus::ENDING_PENDING;
            else if (statusStr == "SONLANDIRMA_IADE")
                status = InternshipApplicationStatus::ENDING_RETURNED;
            else if (statusStr == "SONLANDIRMA_ONAYLANDI")
                status = InternshipApplicationStatus::ENDING_APPROVED;
            else if (statusStr == "STAJ_DEGERLENDIRILDI")
                status = InternshipApplicationStatus::REVIEWED;
            else
                throw std::invalid_argument("Geçersiz Başvuru Durumu");
        }
        else if (key == "iadeGerekcesi")
            rejectionReason = handler.ReadNext<std::string>();

    } while (!handler.IsLastReadLineEmpty());
}

void InternshipApplication::SaveDataToFile(FileHandler& handler)
{
    /* TODO: Impelement this */
}
