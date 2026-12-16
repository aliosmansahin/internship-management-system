#include "PendingTerminationsMenu.h"

#include "InternshipManager.h"

#include "MenuManager.h"

void PendingTerminationsMenu::OnInit()
{
	SetGetterCallback([]()
		{ return InternshipManager::GetInstance().GetAllPendingTerminations(); });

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

void PendingTerminationsMenu::OnShowTitle()
{
	std::cout << "====== BEKLEYEN SONLANDIRMA TALEPLERI ======" << std::endl;
}

void PendingTerminationsMenu::OnShowContent()
{
	if (IsListEmpty())
		std::cout << "Bekleyen sonlandirma talebi yok." << std::endl;
}
