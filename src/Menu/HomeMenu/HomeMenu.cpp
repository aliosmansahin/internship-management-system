#include "HomeMenu.h"

#include "MenuManager.h"
#include "StudentLogin.h"

void HomeMenu::Init()
{
	auto interactionGroup = interactionManager->MakeInteractionGroup("main");

	interactionGroup->AddInteraction("Ogrenci Girisi", []()
									 { MenuManager::GetInstance().NavigateMenu<StudentLogin>(); });
	interactionGroup->AddInteraction("Staj Komisyonu Girisi", []()
									 {
										 // TODO: Redirect to student login
									 });

	interactionManager->UseNextGroup("main");
}

void HomeMenu::ShowTitle()
{
	std::cout << "##########################" << std::endl;
	std::cout << "STAJ YONETIM SISTEMI" << std::endl;
	std::cout << "##########################" << std::endl;
}
