#include "CommissionMemberPanel.h"

#include "SessionManager.h"
#include "MenuManager.h"

void CommissionMemberPanel::OnInit()
{
    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    mainGroup->AddInteraction("Bekleyen Basvurulari Listele", [&]()
                              { MenuManager::GetInstance().NavigateMenu<PendingApplicationMenu>(); });

    mainGroup->AddInteraction("Sonlandirma Taleplerini Listele", [&]()
                              { MenuManager::GetInstance().NavigateMenu<PendingTerminationsMenu>(); });

    mainGroup->AddInteraction("Staj Degerlendirmesi Yap", [&]()
                              { MenuManager::GetInstance().NavigateMenu<ReviewInternshipListMenu>(); });

    mainGroup->AddInteraction("Staj Sonuclarini Listele", [&]()
                              { MenuManager::GetInstance().NavigateMenu<InternshipResultListMenu>(); });

    mainGroup->AddInteraction("Hesaptan Cik", [&]()
                              { Logout(); });

    interactionManager->UseNextGroup("main");
}

void CommissionMemberPanel::OnShowTitle()
{
    std::cout << "=========== STAJ KOMISYONU PANELI ===========" << std::endl;
}

void CommissionMemberPanel::Logout()
{
    SessionManager::GetInstance().SignOut();
    MenuManager::GetInstance().NavigateReplacementMenu<HomeMenu>();
}
