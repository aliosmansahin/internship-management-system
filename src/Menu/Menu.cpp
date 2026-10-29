#include "Menu.h"

Menu::~Menu()
{
    if (interactionManager)
    {
        interactionManager->Close();
        delete interactionManager;
        interactionManager = nullptr;
    }
}

Menu::Menu(bool hasPrev)
{
    interactionManager = new InteractionManager(hasPrev);
    this->showsContent = false;
}

void Menu::Show()
{
#if defined(_WIN32) || defined(_WIN64)
    std::system("cls"); // Windows
#else
    std::system("clear"); // Linux and macOS
#endif

    ShowTitle();

    if (showsContent)
    {
        std::cout << std::endl;

        ShowContent();
    }

    std::cout << std::endl;

    assert(interactionManager->HasInteractions() && "Menu must have interactions to show");

    interactionManager->ShowInteractions();

    std::cout << std::endl;

    interactionManager->Interact();
}