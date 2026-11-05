#include "MyApplicationsMenu.h"

#include "InternshipManager.h"

void MyApplicationsMenu::OnInit()
{
    auto applications = InternshipManager::GetInstance().GetInternshipApplicationsForListing();

    auto applicationsGroup = interactionManager->MakeInteractionGroup("applications");

    for (const auto &application : applications)
    {
        applicationsGroup->AddInteraction(application.title,
                                          [application]() { /* Redirect to application data page */ });
    }

    interactionManager->UseNextGroup("applications");
}

void MyApplicationsMenu::OnShowTitle()
{
    std::cout << "====== BASVURULARIM ======" << std::endl;
}
