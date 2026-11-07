#include "ApplicationDetailsMenu.h"

#include "InternshipManager.h"

void ApplicationDetailsMenu::OnInit()
{
    auto payload = GetPayload();

    unsigned long long appId = payload->GetApplicationId();

    application = InternshipManager::GetInstance().GetInternshipApplicationFromId(appId);

    EnableContentSection();

    if (application)
    {
    }
    else
    {
    }
}

void ApplicationDetailsMenu::OnShowTitle()
{
    std::cout << "====== BASVURU DETAYI ======" << std::endl;
}

void ApplicationDetailsMenu::OnShowContent()
{
    if (application)
    {
        std::cout << "Basvuru bulundu!" << std::endl; // Show application data
    }
    else
    {
        std::cout << "Hata: Istenilen basvuru mevcut degil!" << std::endl;
    }
}
