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

    try
    {
        reviewData = InternshipManager::GetInstance().GetInternshipReviewFromId(appId);

        succeedToGetReviewData = true;
    }
    catch (InternshipManagerErrorCodes error)
    {
        succeedToGetReviewData = false;
    }

    EnableContentSection();

    bool isCommissionMember = SessionManager::GetInstance().HasLoggedInAsCommissionMember();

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
        /* TODO: Write data */
    }
    else if (!succeedToGetResultData)
    {
        std::cout << "Hata: Istenilen staj sonucu mevcut degil!" << std::endl;
    }
    else
    {
        std::cout << "Hata: Staj için degerlendirme bilgileri mevcut değil!" << std::endl;
    }
}
