#include "ReviewInternshipListMenu.h"

#include "InternshipManager.h"

void ReviewInternshipListMenu::OnInit()
{
    SetGetterCallback([]()
        { return InternshipManager::GetInstance().GetAllApprovedTerminations(); });

    OnFailure([](InternshipManagerErrorCodes error)
        { std::cout << "Hata: " << InternshipManager::ErrorCodeToString(error) << std::endl; });

    SetInteractionLabelCallback([](InternshipApplicationListData data)
        { return data.title; });

    SetInteractionActionCallback([](InternshipApplicationListData data)
        { /* TODO: MenuManager */ });

    StartHasListing();

    if (IsListEmpty())
        EnableContentSection();
}

void ReviewInternshipListMenu::OnShowTitle()
{
    std::cout << "====== STAJ DEGERLENDIRMESI ======" << std::endl;
}

void ReviewInternshipListMenu::OnShowContent()
{
    if (IsListEmpty())
        std::cout << "Degerlendirilebilecek staj yok." << std::endl;
}
