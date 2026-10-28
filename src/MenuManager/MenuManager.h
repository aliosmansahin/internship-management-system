#pragma once

#include <memory>

#include "HomeMenu.h"
#include "StudentLogin.h"

class MenuManager
{
public:
    static MenuManager GetInstance()
    {
        static MenuManager manager;
        return manager;
    }

    template <typename T>
    void ShowMenu();
};