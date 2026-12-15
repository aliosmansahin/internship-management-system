#include "InternshipTerminationMenu.h"

#include "InternshipManager.h"
#include "MenuManager.h"

void InternshipTerminationMenu::OnInit()
{
	/* Only approved application can be terminated */
	SetGetterCallback([]()
					  { return InternshipManager::GetInstance().GetApprovedInternshipApplicationsForListing(); });

	OnFailure([](InternshipManagerErrorCodes error)
			  { std::cout << "Hata: " << InternshipManager::ErrorCodeToString(error) << std::endl; });

	SetInteractionLabelCallback([](InternshipTerminationListData data)
								{ return std::to_string(data.id) + " (" + data.title + ")"; });

	SetInteractionActionCallback([](InternshipTerminationListData data)
								 { MenuManager::GetInstance().NavigateMenu<InternshipTerminationDetailsMenu>(std::make_shared<InternshipTerminationDetailsPayload>(data.id)); });

	StartHasListing();

	if (IsListEmpty())
		EnableContentSection();
}

void InternshipTerminationMenu::OnShowTitle()
{
	std::cout << "====== STAJ SONLANDIRMA ======" << std::endl;
}

void InternshipTerminationMenu::OnShowContent()
{
	if (IsListEmpty())
		std::cout << "Sonlandirilabilecek stajiniz yok." << std::endl;
}
