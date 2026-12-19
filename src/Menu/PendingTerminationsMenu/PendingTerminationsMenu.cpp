#include "PendingTerminationsMenu.h"

#include "InternshipManager.h"
#include "MenuManager.h"

#include "CodeToString.h"

void PendingTerminationsMenu::OnInit()
{
	SetGetterCallback([]()
		{ return InternshipManager::GetInstance().GetAllPendingTerminations(); });

	OnFailure([](InternshipManagerErrorCodes error)
		{ std::cout << "Hata: " << Convert::ErrorCodeToString(error) << std::endl; });

	SetInteractionLabelCallback([](InternshipTerminationListData data)
		{ return std::to_string(data.id) + " (" + data.title + ")"; });

	SetInteractionActionCallback([](InternshipTerminationListData data)
		{ MenuManager::GetInstance().NavigateMenu<TerminationDetailsMenu>(std::make_shared<InternshipTerminationDetailsPayload>(data.id)); });

	StartHasListing();

	if (IsListEmpty())
		EnableContentSection();
}

void PendingTerminationsMenu::OnShowTitle()
{
	std::cout << "====== BEKLEYEN SONLANDIRMA TALEPLERI ======" << std::endl;
}

void PendingTerminationsMenu::OnShowContent()
{
	if (IsListEmpty())
		std::cout << "Bekleyen sonlandirma talebi yok." << std::endl;
}
