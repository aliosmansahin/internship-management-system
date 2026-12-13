#include "Menu.h"

Menu::~Menu()
{
    if (interactionManager)
    {
        delete interactionManager;
        interactionManager = nullptr;
    }
}

Menu::Menu()
    : labelWidth(0)
{
    interactionManager = new InteractionManager();
    this->showsContent = false;
}

Menu::Menu(int labelWidth)
    : labelWidth(labelWidth)
{
    interactionManager = new InteractionManager();
    this->showsContent = false;
}

void Menu::Show()
{
#if defined(_WIN32) || defined(_WIN64)
    std::system("cls"); // Windows
#else
    std::system("clear"); // Linux and macOS
#endif

    OnShowTitle();

    if (showsContent)
    {
        std::cout << std::endl;

        OnShowContent();
    }

    std::cout << std::endl;

    while (interactionManager->HasRequestedGroup())
        interactionManager->DoRequestedInteractionGroup();
}