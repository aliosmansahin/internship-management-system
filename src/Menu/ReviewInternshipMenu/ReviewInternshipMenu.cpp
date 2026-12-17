#include "ReviewInternshipMenu.h"

#include "InternshipManager.h"

void ReviewInternshipMenu::OnInit()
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
        if (applicationData.status == InternshipApplicationStatus::ENDING_APPROVED)
        {
            mainGroup->AddInteraction("Degerlendirme Yap", [&]()
                                      { ReviewInternship(); });
        }
    }
    else
    {
    }

    interactionManager->UseNextGroup("main");
}

void ReviewInternshipMenu::OnShowTitle()
{
    std::cout << "====== STAJ DEGERLENDIRMESI ======" << std::endl;
}

void ReviewInternshipMenu::OnShowContent()
{
    if (succeedToGetApplication && succeedToGetTermination)
    {
        std::cout << "--- GENEL BILGILER ---" << std::endl;
        WriteField("Basvuru ID", applicationData.id);
        WriteField("Ogrenci ID", applicationData.studentId);
        WriteField("Ogrenci Tam Ismi", std::string(applicationData.studentData.studentFirstName + " " + applicationData.studentData.studentLastName));
        // TODO: Write other fields of student

        std::cout << std::setw(labelWidth) << std::left << "Basvuru Durumu" << ": ";
        std::cout << InternshipManager::ApplicationStatusToString(applicationData.status);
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
        WriteField("Is Yeri Puani", terminationData.firmScore);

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

void ReviewInternshipMenu::ReviewInternship()
{
    /* TODO: Implement this */
}
