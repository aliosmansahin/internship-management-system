#include "InternshipResultListMenu.h"

#include "InternshipManager.h"
#include "MenuManager.h"

void InternshipResultListMenu::OnInit()
{
    SetGetterCallback([]()
                      { return InternshipManager::GetInstance().GetAllReviewedInternships(); });

    OnFailure([](InternshipManagerErrorCodes error)
              { std::cout << "Hata: " << InternshipManager::ErrorCodeToString(error) << std::endl; });

    SetInteractionLabelCallback([](InternshipResultListData data)
                                { return data.title; });

    SetInteractionActionCallback([](InternshipResultListData data)
                                 { MenuManager::GetInstance().NavigateMenu<InternshipResultMenu>(std::make_shared<InternshipResultPayload>(data.id)); });

    StartHasListing();

    if (IsListEmpty())
        EnableContentSection();
}

void InternshipResultListMenu::OnShowTitle()
{
    std::cout << "====== STAJ SONUCLARI ======" << std::endl;
}

void InternshipResultListMenu::OnShowContent()
{
    if (IsListEmpty())
        std::cout << "Degerlendirilen staj yok." << std::endl;
}
