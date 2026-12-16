#include "InternshipTerminationDetailsMenu.h"

#include "InternshipManager.h"

#include "SessionManager.h"

void InternshipTerminationDetailsMenu::OnInit()
{
    auto payload = GetPayload();

    InternshipId appId = payload->GetApplicationId();
    try
    {
        applicationData = InternshipManager::GetInstance().GetInternshipApplicationFromId(appId);

        succeedToGetApplication = true;
    }
    catch (InternshipManagerErrorCodes error)
    {
        succeedToGetApplication = false;
    }

    try
    {
        terminationData = InternshipManager::GetInstance().GetInternshipTerminationFromId(appId);

        succeedToGetTermination = true;
    }
    catch (InternshipManagerErrorCodes error)
    {
        succeedToGetTermination = false;
    }

    EnableContentSection();

    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    // TODO: Show different interactions depends on the status of the termination

    if (succeedToGetApplication && succeedToGetTermination)
    {
        if (applicationData.status == InternshipApplicationStatus::ENDING_RETURNED)
        {
            mainGroup->AddInteraction("Tekrar Incelemeye Gonder", [&]()
                                      { SendTerminationToReview(); });
        }
        else if (applicationData.status == InternshipApplicationStatus::APPLICATION_APPROVED)
        {
            mainGroup->AddInteraction("Incelemeye Gonder", [&]()
                                      { SendTerminationToReview(); });
        }

        if (applicationData.status == InternshipApplicationStatus::ENDING_PENDING &&
            SessionManager::GetInstance().HasLoggedInAsCommissionMember())
        {
            mainGroup->AddInteraction("Onayla", [&]()
                                      { ApproveInternshipTermination(); });

            mainGroup->AddInteraction("Iade Et", [&]()
                                      { ReturnInternshipTermination(); });
        }
    }
    else
    {
    }

    interactionManager->UseNextGroup("main");
}

void InternshipTerminationDetailsMenu::OnShowTitle()
{
    std::cout << "====== STAJ SONLANIRMA DETAYI ======" << std::endl;
}

void InternshipTerminationDetailsMenu::OnShowContent()
{
    if (succeedToGetApplication && succeedToGetTermination)
    {
        std::cout << "--- GENEL BILGILER ---" << std::endl;
        WriteField("Basvuru ID", applicationData.id);
        WriteField("Ogrenci ID", applicationData.studentId);
        WriteField("Ogrenci Tam Ismi", std::string(applicationData.studentData.studentFirstName + " " + applicationData.studentData.studentLastName));
        // TODO: Write other fields of student

        std::cout << std::setw(labelWidth) << std::left << "Basvuru Durumu" << ": ";
        switch (applicationData.status)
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
        WriteField("Firma Adi", applicationData.firmName);
        WriteField("Faaliyet Alani", applicationData.serviceField);
        WriteField("Adres", applicationData.firmAddress);
        WriteField("Web Sitesi", applicationData.website);
        WriteField("E-posta", applicationData.email);
        WriteField("Telefon", "0" + std::to_string(applicationData.phoneNumber));
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- YETKILI KISI BILGILERI ---" << std::endl;
        WriteField("Ad Soyad", applicationData.authorizedPersonFullname);
        WriteField("Unvani", applicationData.authorizedPersonTitle);
        WriteField("Gorevi", applicationData.authorizedPersonDuty);
        WriteField("E-posta", applicationData.authorizedPersonEmail);
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- STAJ VE CALISMA DETAYLARI ---" << std::endl;
        WriteField("Basvuru Tarihi", applicationData.applicationDate.GetDateFormatted());
        WriteField("Baslangic Tarihi", applicationData.internshipStart.GetDateFormatted());
        WriteField("Bitis Tarihi", applicationData.internshipEnd.GetDateFormatted());
        WriteField("Talep Edilen Gun", applicationData.requestedDays, labelWidth, " gun");
        WriteField("Hesaplanan Gun", applicationData.calculatedWorkDays, labelWidth, " gun");
        WriteField("Ar-Ge Faaliyeti", (applicationData.rdActivityStatus ? "Var" : "Yok"));
        WriteField("Cumartesi Calisma", (applicationData.saturdayWorkStatus ? "Var" : "Yok"));

        std::cout << "------ SONLANDIRMA BILGILERI ------" << std::endl;
        WriteField("Staj Defteri Teslim", (terminationData.internshipLogbook ? "Evet" : "Hayir"));
        WriteField("Muhendis Belgesi Teslim", (terminationData.engineerFile ? "Evet" : "Hayir"));
        WriteField("Imzalar Tam", (terminationData.signatures ? "Evet" : "Hayir"));
        WriteField("Sigorta Uygun", (terminationData.insurance ? "Evet" : "Hayir"));
        WriteField("Fiili Staj Gunu", terminationData.actualInternshipDays, labelWidth, " gun");
        WriteField("Proje Adi", terminationData.projectName);
        WriteField("Proje Aciklamasi", terminationData.projectDescription);
        WriteField("Rapor Aciklamasi", terminationData.reportDescription);
        WriteField("Is Yeri Puani", terminationData.firmPoints);

        if (applicationData.status == InternshipApplicationStatus::ENDING_RETURNED && !applicationData.rejectionReason.empty())
        {
            std::cout << "[!] RED SEBEBI : " << applicationData.rejectionReason << std::endl;
        }
    }
    else if (!succeedToGetApplication)
    {
        std::cout << "Hata: Istenilen basvuru mevcut degil!" << std::endl;
    }
    else
    {
        std::cout << "Hata: Staj için sonlandirma bilgileri mecvut değil!" << std::endl;
    }
}

void InternshipTerminationDetailsMenu::SendTerminationToReview(bool ignoreWarnings)
{
    TestResult testResult = InternshipManager::GetInstance()
                                .TestInternshipTermination(terminationData.internshipId);

    if (!testResult.errors.empty())
    {
        std::cout << std::endl;
        std::cout << "Sonlandirmanin incelemeye gonderilmesi asagidaki nedenlerle basarisiz oldu:" << std::endl;

        for (const auto &error : testResult.errors)
        {
            std::cout << " - " << InternshipManager::ErrorCodeToString(error) << std::endl;
        }

        goto termination_sending_failure;
    }
    else if (!testResult.warnings.empty() && !ignoreWarnings)
    {
        std::cout << std::endl;
        std::cout << "Sonlandirmanin incelemeye gonderilmesi bazi uyarilarla karsilasti:" << std::endl;

        for (const auto &warning : testResult.warnings)
        {
            std::cout << " - " << InternshipManager::WarningCodeToString(warning) << std::endl;
        }

        std::cout << std::endl;
        std::cout << "Halen daha sonlandirmayi gonderebilirsiniz, fakat uyarilari dikkate alin." << std::endl;

        goto termination_sending_warns;
    }
    else
    {
        try
        {
            InternshipManager::GetInstance().SendTerminationToReview(terminationData.internshipId);
        }
        catch (InternshipManagerErrorCodes error)
        {
            std::cout << std::endl;
            std::cout << "Staj sonlandirma incelemeye gonderilemedi!" << std::endl;
            std::cout << "HATA: " << InternshipManager::ErrorCodeToString(error) << std::endl;

            goto termination_sending_failure;
        }

        goto termination_sending_success;
    }

termination_sending_warns: // GOTO label for warnings
    {
        auto warningGroup = interactionManager->MakeInteractionGroup("warning");
        warningGroup->AddInteraction("Yeniden Dene", [&]()
                                     { SendTerminationToReview(); });
        warningGroup->AddInteraction("Sonlandirma Talebini Yinede Gonder", [&]()
                                     { SendTerminationToReview(true); }); // Retry with warning ignorances

        interactionManager->UseNextGroup("warning");

        return;
    }

termination_sending_failure: // GOTO label for failure
    {
        auto errorGroup = interactionManager->MakeInteractionGroup("error");
        errorGroup->AddInteraction("Yeniden Dene", [&]()
                                   { SendTerminationToReview(); });

        interactionManager->UseNextGroup("error");

        return;
    }

termination_sending_success: // GOTO label for success
    {
        std::cout << std::endl;

        std::cout << "Sonlandirma talebi incelemeye gonderildi" << std::endl;

        auto doneGroup = interactionManager->MakeInteractionGroup("done");

        interactionManager->UseNextGroup("done");
    }
}

void InternshipTerminationDetailsMenu::ApproveInternshipTermination()
{
    try
    {
        InternshipManager::GetInstance().ApproveInternshipTermination(terminationData.internshipId);
    }
    catch (InternshipManagerErrorCodes error)
    {
        std::cout << "Hata: " << InternshipManager::ErrorCodeToString(error) << std::endl;

        auto tryAgainGroup = interactionManager->MakeInteractionGroup("try_again");

        tryAgainGroup->AddInteraction("Tekrar Dene", [&]()
                                      { ApproveInternshipTermination(); });

        interactionManager->UseNextGroup("try_again");

        return;
    }

    std::cout << "Sonlandirma onaylandi." << std::endl;

    auto doneGroup = interactionManager->MakeInteractionGroup("done");

    interactionManager->UseNextGroup("done");
}

void InternshipTerminationDetailsMenu::ReturnInternshipTermination()
{
    std::string rejectionReason = GetInputFromUser<std::string>("Iade Gerekcesi");

    RecursiveReturnInternshipTermination(rejectionReason);
}

void InternshipTerminationDetailsMenu::RecursiveReturnInternshipTermination(const std::string &rejectionReason)
{
    try
    {
        InternshipManager::GetInstance().ReturnInternshipTermination(terminationData.internshipId, rejectionReason);
    }
    catch (InternshipManagerErrorCodes error)
    {
        std::cout << "Hata: " << InternshipManager::ErrorCodeToString(error) << std::endl;

        auto tryAgainGroup = interactionManager->MakeInteractionGroup("try_again");

        tryAgainGroup->AddInteraction("Tekrar Dene", [&]()
                                      { RecursiveReturnInternshipTermination(rejectionReason); });

        interactionManager->UseNextGroup("try_again");

        return;
    }

    std::cout << "Sonlandirma belirttiginiz gerekceyle reddedildi." << std::endl;

    auto doneGroup = interactionManager->MakeInteractionGroup("done");

    interactionManager->UseNextGroup("done");
}
