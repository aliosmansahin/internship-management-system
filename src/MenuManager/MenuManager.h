#pragma once

#include <memory>

#include "Menu.h"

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