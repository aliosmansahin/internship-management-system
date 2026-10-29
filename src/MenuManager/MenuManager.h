#pragma once

#include <memory>
#include <stack>

#include "Menu.h"
#include "HomeMenu.h"
#include "StudentLogin.h"

class MenuManager
{
public:
    static MenuManager &GetInstance()
    {
        static MenuManager manager;
        return manager;
    }

    template <typename T>
    void NavigateMenu();

    template <typename T>
    void NavigateReplacementMenu();

    void BackMenu();

private:
    std::stack<std::shared_ptr<Menu>> menuStack;
};