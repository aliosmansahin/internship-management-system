#include "ApplicationDetailsMenu.h"

#include "InternshipManager.h"
#include "SessionManager.h"

#include "CodeToString.h"
#include "ApplicationStatusString.h"

void ApplicationDetailsMenu::OnInit()
{
    auto payload = GetPayload();

    InternshipId appId = payload->GetApplicationId();
    try
    {
        data = InternshipManager::GetInstance().GetInternshipApplicationFromId(appId);

        succeedToGetApplication = true;
    }
    catch (InternshipManagerErrorCodes error)
    {
        switch (error)
        {
        case InternshipManagerErrorCodes::NOTFOUND404:
            break;

        default:
            break;
        }

        succeedToGetApplication = false;
    }

    EnableContentSection();

    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    if (succeedToGetApplication)
    {
        InitHasApplicationFields(HasApplicationFieldsMode::UPDATE);
        SetFields(data);

        if (SessionManager::GetInstance().HasLoggedInAsStudent() &&
            data.status == InternshipApplicationStatus::APPLICATION_RETURNED)
        {
            mainGroup->AddInteraction("Duzenle ve Tekrar Gonder", [&]()
                                      { EditApplicationFields(); });
        }

        if (SessionManager::GetInstance().HasLoggedInAsCommissionMember() &&
            data.status == InternshipApplicationStatus::APPLICATION_PENDING)
        {
            mainGroup->AddInteraction("Onayla", [&]()
                                      { ApproveInternshipApplication(); });

            mainGroup->AddInteraction("Iade Et", [&]()
                                      { ReturnInternshipApplication(); });
        }
    }

    interactionManager->UseNextGroup("main");
}

void ApplicationDetailsMenu::OnShowTitle()
{
    std::cout << "====== BASVURU DETAYI ======" << std::endl;
}

void ApplicationDetailsMenu::OnShowContent()
{
    if (succeedToGetApplication)
    {
        std::cout << "--- GENEL BILGILER ---" << std::endl;
        WriteField("Basvuru ID", data.id);
        WriteField("Ogrenci ID", data.studentId);
        WriteField("Ogrenci Tam Ismi", std::string(data.studentData.studentFirstName + " " + data.studentData.studentLastName));
        WriteField("Ogrenci Bolum", data.studentData.major);
        WriteField("Ogrenci Donem Sayisi", data.studentData.semesterCount);

        std::cout << std::setw(labelWidth) << std::left << "Basvuru Durumu" << ": ";
        std::cout << Convert::ApplicationStatusToString(data.status);
        std::cout << std::endl;
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- FIRMA BILGILERI ---" << std::endl;
        WriteField("Firma Adi", data.firmName);
        WriteField("Faaliyet Alani", data.serviceField);
        WriteField("Adres", data.firmAddress);
        WriteField("Web Sitesi", data.website);
        WriteField("E-posta", data.email);
        WriteField("Telefon", data.phoneNumber.GetNumber());
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- YETKILI KISI BILGILERI ---" << std::endl;
        WriteField("Ad Soyad", data.authorizedPersonFullname);
        WriteField("Unvani", data.authorizedPersonTitle);
        WriteField("Gorevi", data.authorizedPersonDuty);
        WriteField("E-posta", data.authorizedPersonEmail);
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- STAJ VE CALISMA DETAYLARI ---" << std::endl;
        WriteField("Basvuru Tarihi", data.applicationDate.GetDateFormatted());
        WriteField("Baslangic Tarihi", data.internshipStart.GetDateFormatted());
        WriteField("Bitis Tarihi", data.internshipEnd.GetDateFormatted());
        WriteField("Talep Edilen Gun", data.requestedDays, labelWidth, " gun");
        WriteField("Hesaplanan Gun", data.calculatedWorkDays, labelWidth, " gun");
        WriteField("Ar-Ge Faaliyeti", (data.rdActivityStatus ? "Var" : "Yok"));
        WriteField("Cumartesi Calisma", (data.saturdayWorkStatus ? "Var" : "Yok"));

        if (data.status == InternshipApplicationStatus::APPLICATION_RETURNED && !data.rejectionReason.empty())
        {
            std::cout << "[!] RED SEBEBI : " << data.rejectionReason << std::endl;
        }
    }
    else
    {
        std::cout << "Hata: Istenilen basvuru mevcut degil!" << std::endl;
    }
}

void ApplicationDetailsMenu::ApproveInternshipApplication()
{
    try
    {
        InternshipManager::GetInstance().ApproveInternshipApplication(data.id);
    }
    catch (InternshipManagerErrorCodes error)
    {
        std::cout << "Hata: " << Convert::ErrorCodeToString(error) << std::endl;

        auto tryAgainGroup = interactionManager->MakeInteractionGroup("try_again");

        tryAgainGroup->AddInteraction("Tekrar Dene", [&]()
                                      { ApproveInternshipApplication(); });

        interactionManager->UseNextGroup("try_again");

        return;
    }

    std::cout << "Basvuru onaylandi." << std::endl;

    auto doneGroup = interactionManager->MakeInteractionGroup("done");

    interactionManager->UseNextGroup("done");
}

void ApplicationDetailsMenu::ReturnInternshipApplication()
{
    std::string rejectionReason = GetInputFromUser<std::string>("Iade Gerekcesi");

    RecursiveReturnInternshipApplication(rejectionReason);
}

void ApplicationDetailsMenu::RecursiveReturnInternshipApplication(const std::string &rr)
{
    try
    {
        InternshipManager::GetInstance().ReturnInternshipApplication(data.id, rr);
    }
    catch (InternshipManagerErrorCodes error)
    {
        std::cout << "Hata: " << Convert::ErrorCodeToString(error) << std::endl;

        auto tryAgainGroup = interactionManager->MakeInteractionGroup("try_again");

        tryAgainGroup->AddInteraction("Tekrar Dene", [&]()
                                      { RecursiveReturnInternshipApplication(rr); });

        interactionManager->UseNextGroup("try_again");

        return;
    }

    std::cout << "Basvuru belirttiginiz gerekceyle reddedildi." << std::endl;

    auto doneGroup = interactionManager->MakeInteractionGroup("done");

    interactionManager->UseNextGroup("done");
}
