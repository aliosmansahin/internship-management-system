#include "StudentLogin.h"

#include "SessionManager.h"
#include "MenuManager.h"

void StudentLogin::Init()
{
	interactionManager->AddInteraction("Giris Yap", [&]()
									   { Login(); });
}

void StudentLogin::ShowTitle()
{
	std::cout << "--------------------------" << std::endl;
	std::cout << "OGRENCI GIRISI" << std::endl;
	std::cout << "--------------------------" << std::endl;
}

void StudentLogin::Login()
{
	while (true)
	{
		std::cout << "Ogrenci Numarası: ";

		int studentNumber;

		std::cin >> studentNumber; // TODO: String check

		if (SessionManager::GetInstance().LoginAsStudent(studentNumber).get())
		{
			// TODO: MenuManager::GetInstance().NavigateReplacementMenu<StudentPanel>();
			break;
		}
		else
		{
			// TODO: Student number not found
		}
	}
}
