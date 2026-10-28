#include "HomeMenu.h"

#include "MenuManager.h"
#include "StudentLogin.h"

void HomeMenu::Init()
{
	interactionManager->AddInteraction("Ogrenci Girisi", []() {
		MenuManager::GetInstance().ShowMenu<StudentLogin>();
		});
	interactionManager->AddInteraction("Staj Komisyonu Girisi", []() {
		//TODO: Redirect to student login
		});
	interactionManager->AddInteraction("Cikis", []() {}); //Empty callback will exit
}

void HomeMenu::ShowTitle()
{
	std::cout << "##########################" << std::endl;
	std::cout << "STAJ YONETIM SISTEMI" << std::endl;
	std::cout << "##########################" << std::endl;
}
