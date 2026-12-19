#include "MyApplicationsMenu.h"

#include "MenuManager.h"

#include "CodeToString.h"

void MyApplicationsMenu::OnInit()
{
    SetGetterCallback([]()
                      { return InternshipManager::GetInstance().GetInternshipApplicationsForListing(); });

    OnFailure([](InternshipManagerErrorCodes error)
              { std::cout << "Hata: " << Convert::ErrorCodeToString(error) << std::endl; });

    SetInteractionLabelCallback([](InternshipApplicationListData data)
                                { return data.title; });

    SetInteractionActionCallback([](InternshipApplicationListData data)
                                 { MenuManager::GetInstance()
                                       .NavigateMenu<ApplicationDetailsMenu>(std::make_shared<InternshipApplicationDetailsPayload>(data.id)); });

    StartHasListing();

    if (IsListEmpty())
        EnableContentSection();
}

void MyApplicationsMenu::OnShowTitle()
{
    std::cout << "====== BASVURULARIM ======" << std::endl;
}

void MyApplicationsMenu::OnShowContent()
{
    if (IsListEmpty())
        std::cout << "Basvuru yapilmamis." << std::endl;
}
