#include "HomeMenu.h"

#include "MenuManager.h"
#include "StudentLogin.h"

void HomeMenu::Init()
{
	interactionManager->AddInteraction("Ogrenci Girisi", []()
									   { MenuManager::GetInstance().NavigateMenu<StudentLogin>(); });
	interactionManager->AddInteraction("Staj Komisyonu Girisi", []()
									   {
										   // TODO: Redirect to student login
									   });
}

void HomeMenu::ShowTitle()
{
	std::cout << "##########################" << std::endl;
	std::cout << "STAJ YONETIM SISTEMI" << std::endl;
	std::cout << "##########################" << std::endl;
}
