#include "EditReturnedApplicationsMenu.h"

#include "InternshipManager.h"
#include "MenuManager.h"

void EditReturnedApplicationsMenu::OnInit()
{
    std::vector<InternshipApplicationListData> applications;

    bool failedToGetList = false;

    try
    {
        applications = InternshipManager::GetInstance().GetReturnedInternshipApplicationsForListing();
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

void EditReturnedApplicationsMenu::OnShowTitle()
{
    std::cout << "=========== IADE EDILEN BASVURUYU DUZENLE ===========" << std::endl;
}
