#include "EditReturnedApplicationsMenu.h"

#include "MenuManager.h"

void EditReturnedApplicationsMenu::OnInit()
{
    SetGetterCallback([]()
                      { return InternshipManager::GetInstance().GetReturnedInternshipApplicationsForListing(); });

    OnFailure([](InternshipManagerErrorCodes error)
              { std::cout << "Hata: " << InternshipManager::ErrorCodeToString(error) << std::endl; });

    SetInteractionLabelCallback([](InternshipApplicationListData data)
                                { return data.title; });

    SetInteractionActionCallback([&](InternshipApplicationListData application)
                                 {
                                    InitHasApplicationFields(HasApplicationFieldsMode::UPDATE);

                                    InternshipApplicationData data = InternshipManager::GetInstance().GetInternshipApplicationFromId(application.id);

                                    SetFields(data);

                                    EditApplicationFields(); });

    StartHasListing();

    if (IsListEmpty())
        EnableContentSection();
}

void EditReturnedApplicationsMenu::OnShowTitle()
{
    std::cout << "=========== IADE EDILEN BASVURUYU DUZENLE ===========" << std::endl;
}

void EditReturnedApplicationsMenu::OnShowContent()
{
    if (IsListEmpty())
        std::cout << "Iade edilen basvurunuz yok." << std::endl;
}
