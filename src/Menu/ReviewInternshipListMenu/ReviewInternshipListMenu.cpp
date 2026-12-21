#include "ReviewInternshipListMenu.h"

#include "InternshipManager.h"
#include "MenuManager.h"

#include "CodeToString.h"

void ReviewInternshipListMenu::OnInit()
{
    SetGetterCallback([]()
                      { return InternshipManager::GetInstance().GetAllApprovedTerminations(); });

    OnFailure([](InternshipManagerErrorCodes error)
              { std::cout << "Hata: " << Convert::ErrorCodeToString(error) << std::endl; });

    SetInteractionLabelCallback([](InternshipReviewListData data)
                                { return std::to_string(data.id) + " (" + data.title + ")"; });

    SetInteractionActionCallback([](InternshipReviewListData data)
                                 { MenuManager::GetInstance().NavigateMenu<ReviewInternshipMenu>(std::make_shared<InternshipReviewPayload>(data.id)); });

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
