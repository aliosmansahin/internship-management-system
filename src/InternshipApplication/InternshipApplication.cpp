#include "InternshipApplication.h"

InternshipApplication::InternshipApplication(
    const std::string &firmName,
    const std::string &firmAddress,
    const std::string &serviceField,
    unsigned long long phoneNumber,
    const std::string &email,
    const std::string &website,
    const std::string &authorizedPersonFullname,
    const std::string &authorizedPersonDuty,
    const std::string &authorizedPersonEmail,
    const std::string &authorizedPersonTitle,
    bool rdActivityStatus,
    bool saturdayWorkStatus,
    const Date &internshipStart,
    const Date &internshipEnd) : firmName(firmName),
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
                                 internshipStart(internshipStart),
                                 internshipEnd(internshipEnd)
{
}

InternshipApplication::InternshipApplication(
    const InternshipApplicationStatus status,
    const std::string &firmName,
    const std::string &firmAddress,
    const std::string &serviceField,
    unsigned long long phoneNumber,
    const std::string &email,
    const std::string &website,
    const std::string &authorizedPersonFullname,
    const std::string &authorizedPersonDuty,
    const std::string &authorizedPersonEmail,
    const std::string &authorizedPersonTitle,
    bool rdActivityStatus,
    bool saturdayWorkStatus,
    const Date &internshipStart,
    const Date &internshipEnd) : status(status),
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
                                 internshipStart(internshipStart),
                                 internshipEnd(internshipEnd)
{
}

InternshipApplication::InternshipApplication(FileHandler &handler)
{
    while (!handler.IsLastReadLineEmpty())
    {
        std::string key = handler.ReadNext<std::string>();

        /* key-value sequence */
        if (key == "basvuruNo")
            id = handler.ReadNext<unsigned long long>();
        else if (key == "ogrenciNo")
        {
        } // stduentId = handler.ReadNext<int>();
        else if (key == "kurumAdi")
            firmName = handler.ReadNext<std::string>();
        else if (key == "kurumAdresi")
            firmAddress = handler.ReadNext<std::string>();
        else if (key == "uretimHizmetAlani")
            serviceField = handler.ReadNext<std::string>();
        else if (key == "telefon")
            phoneNumber = handler.ReadNext<unsigned long long>();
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
        {
        } // applicationDate = {};
        else if (key == "baslangicTarihi")
            internshipStart = {};
        else if (key == "bitisTarihi")
            internshipEnd = {};
        else if (key == "talepEdilenGun")
        {
        } // requestedDays = handler.ReadNext<int>();
        else if (key == "hesaplananIsGunu")
        {
        } // calculatedWorkDays = handler.ReadNext<int>();
        else if (key == "durum")
        {
        } // status = handler.ReadNext<std::string>();
        else if (key == "iadeGerekcesi")
        {
        } // rejectionReason = handler.ReadNext<std::string>();
    }
}
