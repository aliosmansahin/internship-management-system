#include "StudentLogin.h"

void StudentLogin::Init()
{
	interactionManager->AddInteraction("Giris Yap", [&]() {
		Login();
		});
}

void StudentLogin::ShowTitle()
{
	std::cout << "--------------------------" << std::endl;
	std::cout << "OGRENCI GIRISI" << std::endl;
	std::cout << "--------------------------" << std::endl;
}

void StudentLogin::Login()
{
	std::cout << "Ogrenci Numarası: ";

	int studentNumber;

	std::cin >> studentNumber; //TODO: String check

	//TODO: Session manager

	//TODO: If succeed, proceed to student panel
}
