#include "InternshipResultMenu.h"

#include "InternshipManager.h"
#include "SessionManager.h"

void InternshipResultMenu::OnInit()
{
    auto payload = GetPayload();

    InternshipId appId = payload->GetApplicationId();
    try
    {
        resultData = InternshipManager::GetInstance().GetInternshipResultFromId(appId);

        succeedToGetResultData = true;
    }
    catch (InternshipManagerErrorCodes error)
    {
        succeedToGetResultData = false;
    }

    bool isCommissionMember = SessionManager::GetInstance().HasLoggedInAsCommissionMember();
    if (isCommissionMember)
    {
        try
        {
            reviewData = InternshipManager::GetInstance().GetInternshipReviewFromId(appId);

            succeedToGetReviewData = true;
        }
        catch (InternshipManagerErrorCodes error)
        {
            succeedToGetReviewData = false;
        }
    }

    EnableContentSection();

    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    if (succeedToGetResultData && (!isCommissionMember || succeedToGetReviewData))
    {
    }
    else
    {
    }

    interactionManager->UseNextGroup("main");
}

void InternshipResultMenu::OnShowTitle()
{
    std::cout << "====== STAJ SONUCU ======" << std::endl;
}

void InternshipResultMenu::OnShowContent()
{
    bool isCommissionMember = SessionManager::GetInstance().HasLoggedInAsCommissionMember();

    if (succeedToGetResultData && (!isCommissionMember || succeedToGetReviewData))
    {
        std::cout << "--- STAJ DEGERLENDIRME SONUCU ---" << std::endl;
        WriteField("Ogrenci No", resultData.studentId);
        WriteField("Ad Soyad", resultData.firstName + " " + resultData.lastName);
        WriteField("Kurum", resultData.firmName);
        std::cout << std::endl;
        WriteField("Basvurulan Gun", resultData.appliedDays);
        WriteField("Hesaplanan Is Gunu", resultData.calculatedDays);
        WriteField("Fiili Staj Gunu", resultData.actualDays);
        std::cout << std::endl;
        WriteField("Kabul Edilen Gun", resultData.acceptedDays);
        std::cout << std::endl;
        WriteField("Durum", InternshipManager::ApplicationStatusToString(InternshipApplicationStatus::REVIEWED));
        std::cout << "---------------------------------------------------------" << std::endl;

        if (isCommissionMember)
        {
            /* View more data */
            std::cout << "--- STAJ DEGERLENDIRME VERILERI ---" << std::endl;
            WriteField("Proje Puani", reviewData.projectScore);
            WriteField("Duzen Puani", reviewData.designScore);
            WriteField("Sunum Puani", reviewData.presentationScore);
            WriteField("Icerik Puani", reviewData.contentScore);
            WriteField("Mulakat Puani", reviewData.interviewScore);
            std::cout << std::endl;
            WriteField("Firma Puani", reviewData.firmScore);
            std::cout << std::endl;
            WriteField("Toplam Puan", reviewData.totalScore);
            std::cout << "---------------------------------------------------------" << std::endl;
        }
    }
    else if (!succeedToGetResultData)
    {
        std::cout << "Hata: Istenilen staj sonucu mevcut degil!" << std::endl;
    }
    else
    {
        std::cout << "Hata: Staj icin degerlendirme bilgileri mevcut değil!" << std::endl;
    }
}
