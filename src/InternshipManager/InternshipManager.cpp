#include "InternshipManager.h"

#include "FileHandler.h"
#include "Date.h"

InternshipManager::InternshipManager()
{
    /*
        Here, the class loads all the internship applications, end requests, etc...,
        We are loading all data from files,
        so it is the efficient way to store them in the ram
    */

    LoadAllInternshipApplications();
}

InternshipManager::~InternshipManager()
{
    // TODO: Save data
}

void InternshipManager::LoadAllInternshipApplications()
{
    FileHandler handler("basvurular.txt", "=", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return;

    /* Application data variables, reset each new internship iteration */
    unsigned long long applicationId = 0;
    int studentId = -1;

    std::string firmName = "";
    std::string firmAddress = "";
    std::string serviceField = "";
    unsigned long long phoneNumber = 0;
    std::string email = "";
    std::string website = "";

    std::string authorizedPersonFullname = "";
    std::string authorizedPersonDuty = "";
    std::string authorizedPersonEmail = "";
    std::string authorizedPersonTitle = "";

    bool rdActivityStatus = false;
    bool saturdayWorkStatus = false;

    Date internshipStart;
    Date internshipEnd;

    while (!handler.IsEndOfFile())
    {
        std::string key = handler.ReadNext<std::string>();

        /* key-value sequence, TODO: Find a better way to dynamicly assign proper variable from key instead of if else */
        if (key == "basvuruNo")
            applicationId = handler.ReadNext<unsigned long long>();
        else if (key == "ogrenciNo")
            studentId = handler.ReadNext<int>();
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

        if (handler.IsLastReadLineEmpty())
        {
            // End of the current application data

            /* Create the internship application, after that, reset all data to new read */

            auto internshipApplication = std::make_unique<InternshipApplication>(firmName,
                                                                                 firmAddress,
                                                                                 serviceField,
                                                                                 phoneNumber,
                                                                                 email,
                                                                                 website,
                                                                                 authorizedPersonFullname,
                                                                                 authorizedPersonDuty,
                                                                                 authorizedPersonEmail,
                                                                                 authorizedPersonTitle,
                                                                                 rdActivityStatus,
                                                                                 saturdayWorkStatus,
                                                                                 internshipStart,
                                                                                 internshipEnd);

            internshipApplications.insert({applicationId, std::move(internshipApplication)});

            applicationId = 0;
            studentId = -1;

            firmName = "";
            firmAddress = "";
            serviceField = "";
            phoneNumber = 0;
            email = "";
            website = "";

            authorizedPersonFullname = "";
            authorizedPersonDuty = "";
            authorizedPersonEmail = "";
            authorizedPersonTitle = "";

            rdActivityStatus = false;
            saturdayWorkStatus = false;

            internshipStart = Date();
            internshipEnd = Date();
        }
    }
}
