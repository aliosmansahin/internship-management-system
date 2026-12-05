#include "StudentPanel.h"

#include "SessionManager.h"
#include "MenuManager.h"

void StudentPanel::OnInit()
{
    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    mainGroup->AddInteraction("Yeni Staj Basvurusu", [&]()
                              { MenuManager::GetInstance().NavigateMenu<NewInternshipApplicationMenu>(); });

    mainGroup->AddInteraction("Basvurularimi Goruntule", [&]()
                              { MenuManager::GetInstance().NavigateMenu<MyApplicationsMenu>(); });

    mainGroup->AddInteraction("Iade Edilen Basvuruyu Goruntule", [&]()
                              { MenuManager::GetInstance().NavigateMenu<EditReturnedApplicationsMenu>(); });

    mainGroup->AddInteraction("Staj Sonlandirma Islemi", []() {});
    mainGroup->AddInteraction("Staj Sonucumu Goruntule", []() {});
    mainGroup->AddInteraction("Hesaptan Cik", [&]()
                              { Logout(); });

    interactionManager->UseNextGroup("main");
}

void StudentPanel::OnShowTitle()
{
    std::cout << "=========== OGRENCI PANELI ===========" << std::endl;
}

void StudentPanel::Logout()
{
    SessionManager::GetInstance().SignOut();
    MenuManager::GetInstance().NavigateReplacementMenu<HomeMenu>();
}
