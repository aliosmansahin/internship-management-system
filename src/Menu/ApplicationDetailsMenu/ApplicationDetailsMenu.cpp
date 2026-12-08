#include "ApplicationDetailsMenu.h"

#include "InternshipManager.h"
#include "SessionManager.h"

void ApplicationDetailsMenu::OnInit()
{
    auto payload = GetPayload();

    unsigned long long appId = payload->GetApplicationId();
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

    // TODO: Show different interactions depends on the status of the application

    if (succeedToGetApplication)
    {
        InitHasApplicationFields(HasApplicationFieldsMode::UPDATE);
        SetFields(data);

        if (data.status == InternshipApplicationStatus::APPLICATION_RETURNED)
        {
            mainGroup->AddInteraction("Duzenle ve Tekrar Gonder", [&]()
                                      { EditApplicationFields(); });
        }

        if (data.status == InternshipApplicationStatus::APPLICATION_PENDING &&
            SessionManager::GetInstance().HasLoggedInAsCommissionMember())
        {
            mainGroup->AddInteraction("Onayla", [&]()
                                      { ApproveInternshipApplication(); });

            mainGroup->AddInteraction("Iade Et", [&]()
                                      { ReturnInternshipApplication(); });
        }
    }
    else
    {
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
        WriteField("Basvuru ID", data.id, labelWidth);
        WriteField("Ogrenci ID", data.studentId, labelWidth);
        WriteField("Ogrenci Tam Ismi", std::string(data.studentData.studentFirstName + " " + data.studentData.studentLastName), labelWidth);
        // TODO: Write other fields of student

        std::cout << std::setw(labelWidth) << std::left << "Basvuru Durumu" << ": ";
        switch (data.status)
        {
        case InternshipApplicationStatus::APPLICATION_PENDING:
            std::cout << "BASVURU_BEKLIYOR";
            break;
        case InternshipApplicationStatus::APPLICATION_RETURNED:
            std::cout << "BASVURU_IADE";
            break;
        case InternshipApplicationStatus::APPLICATION_APPROVED:
            std::cout << "BASVURU_ONAYLANDI";
            break;
        case InternshipApplicationStatus::ENDING_PENDING:
            std::cout << "SONLANDIRMA_BEKLIYOR";
            break;
        case InternshipApplicationStatus::ENDING_RETURNED:
            std::cout << "SONLANDIRMA_IADE";
            break;
        case InternshipApplicationStatus::REVIEWED:
            std::cout << "DEGERLENDIRILDI";
            break;
        default:
            std::cout << "BILINMIYOR";
            break;
        }
        std::cout << std::endl;
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- FIRMA BILGILERI ---" << std::endl;
        WriteField("Firma Adi", data.firmName, labelWidth);
        WriteField("Faaliyet Alani", data.serviceField, labelWidth);
        WriteField("Adres", data.firmAddress, labelWidth);
        WriteField("Web Sitesi", data.website, labelWidth);
        WriteField("E-posta", data.email, labelWidth);
        WriteField("Telefon", "0" + std::to_string(data.phoneNumber), labelWidth);
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- YETKILI KISI BILGILERI ---" << std::endl;
        WriteField("Ad Soyad", data.authorizedPersonFullname, labelWidth);
        WriteField("Unvani", data.authorizedPersonTitle, labelWidth);
        WriteField("Gorevi", data.authorizedPersonDuty, labelWidth);
        WriteField("E-posta", data.authorizedPersonEmail, labelWidth);
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- STAJ VE CALISMA DETAYLARI ---" << std::endl;
        WriteField("Basvuru Tarihi", data.applicationDate.GetDateFormatted(), labelWidth);
        WriteField("Baslangic Tarihi", data.internshipStart.GetDateFormatted(), labelWidth);
        WriteField("Bitis Tarihi", data.internshipEnd.GetDateFormatted(), labelWidth);
        WriteField("Talep Edilen Gun", data.requestedDays, labelWidth, " gun");
        WriteField("Hesaplanan Gun", data.calculatedWorkDays, labelWidth, " gun");
        WriteField("Ar-Ge Faaliyeti", (data.rdActivityStatus ? "Var" : "Yok"), labelWidth);
        WriteField("Cumartesi Calisma", (data.saturdayWorkStatus ? "Var" : "Yok"), labelWidth);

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
        std::cout << "Hata: " << InternshipManager::ErrorCodeToString(error) << std::endl;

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

    /*
        This is the recursive function to return internship application,
        to not add a new method to the class.
        If it throws an exception that indicates InternshipManager has failed,
        it will recall itself if user selects, or backs
    */
    std::function<void(const std::string &rr)> recursiveReturnFunc = [&](const std::string &rr)
    {
        try
        {
            InternshipManager::GetInstance().ReturnInternshipApplication(data.id, rejectionReason);
        }
        catch (InternshipManagerErrorCodes error)
        {
            std::cout << "Hata: " << InternshipManager::ErrorCodeToString(error) << std::endl;

            auto tryAgainGroup = interactionManager->MakeInteractionGroup("try_again");

            tryAgainGroup->AddInteraction("Tekrar Dene", [&]()
                                          { recursiveReturnFunc(rr); });

            interactionManager->UseNextGroup("try_again");

            return;
        }

        std::cout << "Basvuru belirttiginiz gerekceyle reddedildi." << std::endl;

        auto doneGroup = interactionManager->MakeInteractionGroup("done");

        interactionManager->UseNextGroup("done");
    };

    recursiveReturnFunc(rejectionReason);
}
