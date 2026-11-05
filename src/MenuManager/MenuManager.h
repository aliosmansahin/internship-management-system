#pragma once

#include <memory>
#include <stack>

#include "Menu.h"
#include "HomeMenu.h"
#include "StudentLogin.h"
#include "CommissionMemberLogin.h"
#include "StudentPanel.h"
#include "NewInternshipApplicationMenu.h"
#include "MyApplicationsMenu.h"

enum class NavigateRequestMode
{
    NORMAL,
    REPLACEMENT,
    BACK,
    NOTHING, // Terminates application
};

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

public:
    bool IsRequested() { return navigationMode != NavigateRequestMode::NOTHING; }
    bool HasPreviousMenu() { return menuStack.size() > 1; }

public:
    void DoRequestedNavigation();

private:
    std::stack<std::shared_ptr<Menu>> menuStack;

    std::shared_ptr<Menu> nextMenu;
    NavigateRequestMode navigationMode = NavigateRequestMode::NOTHING;
};