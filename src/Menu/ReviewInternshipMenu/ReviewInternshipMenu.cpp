#include "ReviewInternshipMenu.h"

#include "InternshipManager.h"

#include "CodeToString.h"
#include "ApplicationStatusString.h"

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

    if (succeedToGetApplication && succeedToGetTermination)
    {
        /* Initialize fields */
        InitFields();

        if (applicationData.status == InternshipApplicationStatus::ENDING_APPROVED)
        {
            mainGroup->AddInteraction("Degerlendirme Yap", [&]()
                                      { ReviewInternship(); });
        }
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
        WriteField("Ogrenci Bolum", applicationData.studentData.major);
        WriteField("Ogrenci Donem Sayisi", applicationData.studentData.semesterCount);

        std::cout << std::setw(labelWidth) << std::left << "Basvuru Durumu" << ": ";
        std::cout << Convert::ApplicationStatusToString(applicationData.status);
        std::cout << std::endl;
        std::cout << "---------------------------------------------------------" << std::endl;

        std::cout << "--- FIRMA BILGILERI ---" << std::endl;
        WriteField("Firma Adi", applicationData.firmName);
        WriteField("Faaliyet Alani", applicationData.serviceField);
        WriteField("Adres", applicationData.firmAddress);
        WriteField("Web Sitesi", applicationData.website);
        WriteField("E-posta", applicationData.email);
        WriteField("Telefon", applicationData.phoneNumber.GetNumber());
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
        std::cout << "Hata: Staj icin sonlandirma bilgileri mecvut değil!" << std::endl;
    }
}

void ReviewInternshipMenu::InitFields()
{
    fields = {
        {1, "Proje Puani",
         [&]()
         { std::cout << projectScore; },
         [&]()
         {
             projectScore = GetScoreFromUser("Proje Puani");
         }},
        {2, "Duzen Puani",
         [&]()
         { std::cout << designScore; },
         [&]()
         {
             designScore = GetScoreFromUser("Duzen Puani");
         }},
        {3, "Sunum Puani",
         [&]()
         { std::cout << presentationScore; },
         [&]()
         {
             presentationScore = GetScoreFromUser("Sunum Puani");
         }},
        {4, "Icerik Puani",
         [&]()
         { std::cout << contentScore; },
         [&]()
         {
             contentScore = GetScoreFromUser("Icerik Puani");
         }},
        {5, "Mulakat Puani",
         [&]()
         { std::cout << interviewScore; },
         [&]()
         {
             interviewScore = GetScoreFromUser("Mulakat Puani");
         }},
    };
}

void ReviewInternshipMenu::ReviewInternship()
{
    std::cout << std::endl;
    std::cout << "Puanlari girin." << std::endl
              << std::endl;

    GetInputs();

    ConfirmInputs();
}

void ReviewInternshipMenu::SendReview()
{
    try
    {
        InternshipManager::GetInstance().ReviewInternship(terminationData.internshipId,
                                                          projectScore,
                                                          designScore,
                                                          presentationScore,
                                                          contentScore,
                                                          interviewScore);
    }
    catch (InternshipManagerErrorCodes error)
    {
        std::cout << "Staj degerlendirmesi basarisiz!" << std::endl;
        std::cout << "Hata: " << Convert::ErrorCodeToString(error) << std::endl;

        auto errorGroup = interactionManager->MakeInteractionGroup("error");

        errorGroup->AddInteraction("Yeniden Dene", [&]()
                                   { SendReview(); });

        errorGroup->AddInteraction("Girdileri Duzenle", [&]()
                                   { EditInputs(); });

        interactionManager->UseNextGroup("error");

        return;
    }

    std::cout << "Staj degerlendirildi!" << std::endl;

    auto doneGroup = interactionManager->MakeInteractionGroup("done");

    interactionManager->UseNextGroup("done");
}

void ReviewInternshipMenu::GetInputs()
{
    for (const auto &field : fields)
    {
        field.editField();
    }
}

void ReviewInternshipMenu::EditInputs()
{
    std::cout << std::endl;
    std::cout << "----- Degerlendirmeyi Duzenle -----" << std::endl;
    std::cout << "Duzenlemek istediginiz puani basindaki sayiyi secerek guncelleyin." << std::endl;

    auto fieldsGroup = interactionManager->MakeInteractionGroup("fields", false);
    fieldsGroup->AddInteraction("Tamam", [&]()
                                { ConfirmInputs(); });

    for (size_t i = 0; i < fields.size(); ++i)
    {
        fieldsGroup->AddInteraction(fields[i].label, [&, i]()
                                    {
                                        fields[i].editField();
                                        EditInputs(); // Recursive call to get another edit input
                                    });
    }

    interactionManager->UseNextGroup("fields");
}

void ReviewInternshipMenu::PrintInputs()
{
    for (const auto &field : fields)
    {
        std::cout << field.label << ": ";
        field.printValue();
        std::cout << std::endl;
    }
}

void ReviewInternshipMenu::ConfirmInputs()
{
    std::cout << std::endl;

    std::cout << "------ DEGERLENDIRME TASLAGI ------" << std::endl;

    PrintInputs();

    auto confirmGroup = interactionManager->MakeInteractionGroup("confirm");
    confirmGroup->AddInteraction("Puanlari Duzenle", [&]()
                                 { EditInputs(); });
    confirmGroup->AddInteraction("Puanlari Onayla", [&]()
                                 { SendReview(); });

    interactionManager->UseNextGroup("confirm");
}

double ReviewInternshipMenu::GetScoreFromUser(const std::string &label)
{
    while (true)
    {
        double score = GetInputFromUser<double>(label + " (0 - 100)");
        if (score < 0 || score > 100)
        {
            std::cout << "Gecersiz puan girildi!" << std::endl;
            continue;
        }

        return score;
    }
}
