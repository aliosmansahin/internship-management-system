#include "HomeMenu.h"

#include "MenuManager.h"
#include "StudentLogin.h"
#include "CommissionMemberLogin.h"

void HomeMenu::OnInit()
{
	auto interactionGroup = interactionManager->MakeInteractionGroup("main");

	interactionGroup->AddInteraction("Ogrenci Girisi", []()
									 { MenuManager::GetInstance().NavigateMenu<StudentLogin>(); });
	interactionGroup->AddInteraction("Staj Komisyonu Girisi", []()
									 { MenuManager::GetInstance().NavigateMenu<CommissionMemberLogin>(); });

	interactionManager->UseNextGroup("main");
}

void HomeMenu::OnShowTitle()
{
	std::cout << "##########################" << std::endl;
	std::cout << "STAJ YONETIM SISTEMI" << std::endl;
	std::cout << "##########################" << std::endl;
}
