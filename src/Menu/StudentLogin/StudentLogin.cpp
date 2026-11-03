#include "StudentLogin.h"

#include "SessionManager.h"
#include "MenuManager.h"

void StudentLogin::OnInit()
{
	auto mainGroup = interactionManager->MakeInteractionGroup("main");

	mainGroup->AddInteraction("Giris Yap", [&]()
							  { Login(); });

	auto tryAgainGroup = interactionManager->MakeInteractionGroup("try_again");

	tryAgainGroup->AddInteraction("Tekrar Dene", [&]()
								  { Login(); });

	interactionManager->UseNextGroup("main");
}

void StudentLogin::OnShowTitle()
{
	std::cout << "--------------------------" << std::endl;
	std::cout << "OGRENCI GIRISI" << std::endl;
	std::cout << "--------------------------" << std::endl;
}

void StudentLogin::Login()
{
	int studentNumber = GetInputFromUser<int>("Ogrenci Numarasi");

	if (SessionManager::GetInstance().LoginAsStudent(studentNumber))
	{
		MenuManager::GetInstance().NavigateReplacementMenu<StudentPanel>();
	}
	else
	{
		std::cout << "Ogrenci bulunamadi!" << std::endl;

		interactionManager->UseNextGroup("try_again");
	}
}
