#include "MyApplicationsMenu.h"

#include "InternshipManager.h"
#include "MenuManager.h"

void MyApplicationsMenu::OnInit()
{
    auto applications = InternshipManager::GetInstance().GetInternshipApplicationsForListing();

    auto applicationsGroup = interactionManager->MakeInteractionGroup("applications");

    if (applications.has_value()) {
        for (const auto &application : applications.value())
        {
            applicationsGroup->AddInteraction(application.title,
                                              [application]()
                                              { MenuManager::GetInstance()
                                                    .NavigateMenu<ApplicationDetailsMenu>(std::make_shared<InternshipApplicationDetailsPayload>(application.id)); });
        }
    }

    interactionManager->UseNextGroup("applications");
}

void MyApplicationsMenu::OnShowTitle()
{
    std::cout << "====== BASVURULARIM ======" << std::endl;
}
