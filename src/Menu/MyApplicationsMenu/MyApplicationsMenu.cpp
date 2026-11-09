#include "MyApplicationsMenu.h"

#include "InternshipManager.h"
#include "MenuManager.h"

void MyApplicationsMenu::OnInit()
{
    std::vector<InternshipApplicationListData> applications;

    bool failedToGetList = false;

    try
    {
        applications = InternshipManager::GetInstance().GetInternshipApplicationsForListing();
    }
    catch (InternshipManagerErrorCodes error)
    {
        failedToGetList = true;
    }

    auto applicationsGroup = interactionManager->MakeInteractionGroup("applications");

    interactionManager->UseNextGroup("applications");

    if (failedToGetList)
    {
        return;
    }

    for (const auto &application : applications)
    {
        applicationsGroup->AddInteraction(application.title,
                                          [application]()
                                          { MenuManager::GetInstance()
                                                .NavigateMenu<ApplicationDetailsMenu>(std::make_shared<InternshipApplicationDetailsPayload>(application.id)); });
    }
}

void MyApplicationsMenu::OnShowTitle()
{
    std::cout << "====== BASVURULARIM ======" << std::endl;
}
