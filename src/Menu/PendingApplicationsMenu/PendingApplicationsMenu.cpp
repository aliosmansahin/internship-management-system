#include "PendingApplicationsMenu.h"

#include <string>

#include "MenuManager.h"

#include "CodeToString.h"

void PendingApplicationMenu::OnInit()
{
	SetGetterCallback([]()
					  { return InternshipManager::GetInstance().GetAllPendingApplications(); });

	OnFailure([](InternshipManagerErrorCodes error)
			  { std::cout << "Hata: " << Convert::ErrorCodeToString(error) << std::endl; });

	SetInteractionLabelCallback([](InternshipApplicationListData data)
								{ return std::to_string(data.id) + " (" + data.title + ")"; });

	SetInteractionActionCallback([](InternshipApplicationListData data)
								 { MenuManager::GetInstance().NavigateMenu<ApplicationDetailsMenu>(std::make_shared<InternshipApplicationDetailsPayload>(data.id)); });

	StartHasListing();

	if (IsListEmpty())
		EnableContentSection();
}

void PendingApplicationMenu::OnShowTitle()
{
	std::cout << "====== BEKLEYEN BASVURULAR ======" << std::endl;
}

void PendingApplicationMenu::OnShowContent()
{
	if (IsListEmpty())
		std::cout << "Bekleyen basvuru yok." << std::endl;
}
