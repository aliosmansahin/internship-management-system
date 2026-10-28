#pragma once

#include <iostream>

#include "InteractionManager.h"

class Menu
{
public:
    virtual ~Menu() {
        if (interactionManager) {
            delete interactionManager;
            interactionManager = nullptr;
        }
    };
    Menu() {
        interactionManager = new InteractionManager();
    }

    Menu(const Menu&) = delete;
    Menu& operator=(const Menu&) = delete;

    virtual void Init() = 0;
    virtual void Show() {
#if defined(_WIN32) || defined(_WIN64)
        std::system("cls"); // Windows
#else
        std::system("clear"); // Linux and macOS
#endif
    
        ShowTitle();

        std::cout << std::endl;

        interactionManager->ShowInteractions();

        std::cout << std::endl;

        interactionManager->Interact();
    }

protected:
    virtual void ShowTitle() = 0;

protected:
    InteractionManager* interactionManager;
};