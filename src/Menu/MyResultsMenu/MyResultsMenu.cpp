#include "MyResultsMenu.h"

#include "InternshipManager.h"
#include "MenuManager.h"

#include "CodeToString.h"

void MyResultsMenu::OnInit()
{
    SetGetterCallback([]()
                      { return InternshipManager::GetInstance().GetInternshipResultsForListing(); });

    OnFailure([](InternshipManagerErrorCodes error)
              { std::cout << "Hata: " << Convert::ErrorCodeToString(error) << std::endl; });

    SetInteractionLabelCallback([](InternshipResultListData data)
                                { return data.title; });

    SetInteractionActionCallback([](InternshipResultListData data)
                                 { MenuManager::GetInstance()
                                       .NavigateMenu<InternshipResultMenu>(std::make_shared<InternshipResultPayload>(data.id)); });

    StartHasListing();

    if (IsListEmpty())
        EnableContentSection();
}

void MyResultsMenu::OnShowTitle()
{
    std::cout << "====== STAJ SONUCLARIM ======" << std::endl;
}

void MyResultsMenu::OnShowContent()
{
    if (IsListEmpty())
        std::cout << "Staj sonucu yok." << std::endl;
}
