#include "NewInternshipApplicationMenu.h"

#include "Date.h"

#include "InternshipManager.h"

void NewInternshipApplicationMenu::OnInit()
{
    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    mainGroup->AddInteraction("Basvuru Olustur", [&]()
                              { GetApplicationInputs(); });

    interactionManager->UseNextGroup("main");

    InitHasApplicationFields(HasApplicationFieldsMode::CREATE);
}

void NewInternshipApplicationMenu::OnShowTitle()
{
    std::cout << "=========== YENI STAJ BASVURUSU ===========" << std::endl;
}

void NewInternshipApplicationMenu::GetApplicationInputs()
{
    GetFields();

    ConfirmInputs();
}
