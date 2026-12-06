#include "CommissionMemberPanel.h"

#include "SessionManager.h"
#include "MenuManager.h"

void CommissionMemberPanel::OnInit()
{
    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    mainGroup->AddInteraction("Bekleyen Basvurulari Listele", [&]() {
        MenuManager::GetInstance().NavigateMenu<PendingApplicationMenu>();
    });

    mainGroup->AddInteraction("Basvuru Detaylarini Goruntule", [&]() {});

    mainGroup->AddInteraction("Basvuruyu Onayla", [&]() {});

    mainGroup->AddInteraction("Basvuruyu Iade Et", [&]() {});

    mainGroup->AddInteraction("Sonlandirma Taleplerini Listele", [&]() {});

    mainGroup->AddInteraction("Sonlandirma Talebini Incele", [&]() {});

    mainGroup->AddInteraction("Staj Degerlendirmesi Yap", [&]() {});

    mainGroup->AddInteraction("Staj Sonuclarini Listele", [&]() {});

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
