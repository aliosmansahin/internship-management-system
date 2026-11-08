#include "ApplicationDetailsMenu.h"

#include "InternshipManager.h"

void ApplicationDetailsMenu::OnInit()
{
    auto payload = GetPayload();

    unsigned long long appId = payload->GetApplicationId();

    auto application = InternshipManager::GetInstance().GetInternshipApplicationFromId(appId);

    EnableContentSection();

    succeedToGetApplication = application.has_value();

    if (succeedToGetApplication)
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
    if (succeedToGetApplication)
    {
        std::cout << "Basvuru bulundu!" << std::endl; // Show application data
    }
    else
    {
        std::cout << "Hata: Istenilen basvuru mevcut degil!" << std::endl;
    }
}
