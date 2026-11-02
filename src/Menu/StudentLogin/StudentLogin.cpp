#include "StudentLogin.h"

#include "SessionManager.h"
#include "MenuManager.h"

void StudentLogin::Init()
{
	auto mainGroup = interactionManager->MakeInteractionGroup("main");

	mainGroup->AddInteraction("Giris Yap", [&]()
							  { Login(); });

	auto tryAgainGroup = interactionManager->MakeInteractionGroup("try_again");

	tryAgainGroup->AddInteraction("Tekrar Dene", [&]()
								  { Login(); });

	interactionManager->UseNextGroup("main");
}

void StudentLogin::ShowTitle()
{
	std::cout << "--------------------------" << std::endl;
	std::cout << "OGRENCI GIRISI" << std::endl;
	std::cout << "--------------------------" << std::endl;
}

void StudentLogin::Login()
{
	std::cout << "Ogrenci Numarası: " << std::flush;

	int studentNumber;

	std::cin.clear();

	std::cin >> studentNumber; // TODO: String check

	if (SessionManager::GetInstance().LoginAsStudent(studentNumber).get())
	{
		// TODO: MenuManager::GetInstance().NavigateReplacementMenu<StudentPanel>();
	}
	else
	{
		std::cout << "Ogrenci bulunamadi!" << std::endl;

		interactionManager->UseNextGroup("try_again");
	}
}
