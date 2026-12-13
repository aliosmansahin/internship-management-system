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
        terminationData = InternshipManager::GetInstance().GetInternshipTerminationFromId(appId);

        succeedToGetData = true;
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

        succeedToGetData = false;
    }

    EnableContentSection();

    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    // TODO: Show different interactions depends on the status of the termination

    if (succeedToGetData)
    {
        if (applicationData.status == InternshipApplicationStatus::ENDING_RETURNED)
        {
            mainGroup->AddInteraction("Tekrar Gonder", [&]()
                { /*EditApplicationFields();*/ });
        }

        if (applicationData.status == InternshipApplicationStatus::ENDING_PENDING &&
            SessionManager::GetInstance().HasLoggedInAsCommissionMember())
        {
           /* mainGroup->AddInteraction("Onayla", [&]()
                { ApproveInternshipTermination(); });

            mainGroup->AddInteraction("Iade Et", [&]()
                { ReturnInternshipTermination(); });*/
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
    if (succeedToGetData)
    {
        std::cout << "--- GENEL BILGILER ---" << std::endl;
        WriteField("Basvuru ID", applicationData.id, labelWidth);
        WriteField("Ogrenci ID", applicationData.studentId, labelWidth);
        WriteField("Ogrenci Tam Ismi", std::string(applicationData.studentData.studentFirstName + " " + applicationData.studentData.studentLastName), labelWidth);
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
        WriteField("Firma Adi", applicationData.firmName, labelWidth);
        WriteField("Faaliyet Alani", applicationData.serviceField, labelWidth);
        WriteField("Adres", applicationData.firmAddress, labelWidth);
        WriteField("Web Sitesi", applicationData.website, labelWidth);
        WriteField("E-posta", applicationData.email, labelWidth);
        WriteField("Telefon", "0" + std::to_string(applicationData.phoneNumber), labelWidth);
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- YETKILI KISI BILGILERI ---" << std::endl;
        WriteField("Ad Soyad", applicationData.authorizedPersonFullname, labelWidth);
        WriteField("Unvani", applicationData.authorizedPersonTitle, labelWidth);
        WriteField("Gorevi", applicationData.authorizedPersonDuty, labelWidth);
        WriteField("E-posta", applicationData.authorizedPersonEmail, labelWidth);
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- STAJ VE CALISMA DETAYLARI ---" << std::endl;
        WriteField("Basvuru Tarihi", applicationData.applicationDate.GetDateFormatted(), labelWidth);
        WriteField("Baslangic Tarihi", applicationData.internshipStart.GetDateFormatted(), labelWidth);
        WriteField("Bitis Tarihi", applicationData.internshipEnd.GetDateFormatted(), labelWidth);
        WriteField("Talep Edilen Gun", applicationData.requestedDays, labelWidth, " gun");
        WriteField("Hesaplanan Gun", applicationData.calculatedWorkDays, labelWidth, " gun");
        WriteField("Ar-Ge Faaliyeti", (applicationData.rdActivityStatus ? "Var" : "Yok"), labelWidth);
        WriteField("Cumartesi Calisma", (applicationData.saturdayWorkStatus ? "Var" : "Yok"), labelWidth);

        std::cout << "------ SONLANDIRMA BILGILERI ------" << std::endl;
        WriteField("Staj Defteri Teslim", (terminationData.internshipLogbook ? "Evet" : "Hayir"), labelWidth);
        WriteField("Muhendis Belgesi Teslim", (terminationData.engineerFile ? "Evet" : "Hayir"), labelWidth);
        WriteField("Imzalar Tam", (terminationData.signatures ? "Evet" : "Hayir"), labelWidth);
        WriteField("Sigorta Uygun", (terminationData.insurance ? "Evet" : "Hayir"), labelWidth);
        WriteField("Fiili Staj Gunu", terminationData.actualInternshipDays, labelWidth, " gun");
        WriteField("Proje Adi", terminationData.projectName, labelWidth);
        WriteField("Proje Aciklamasi", terminationData.projectDescription, labelWidth);
        WriteField("Rapor Aciklamasi", terminationData.reportDescription, labelWidth);
        WriteField("Is Yeri Puani", terminationData.firmPoints, labelWidth);

        if (applicationData.status == InternshipApplicationStatus::ENDING_RETURNED && !applicationData.rejectionReason.empty())
        {
            std::cout << "[!] RED SEBEBI : " << applicationData.rejectionReason << std::endl;
        }
    }
    else
    {
        std::cout << "Hata: Istenilen basvuru mevcut degil!" << std::endl;
    }
}
