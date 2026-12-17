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
#include "ApplicationDetailsMenu.h"
#include "EditReturnedApplicationsMenu.h"
#include "CommissionMemberPanel.h"
#include "PendingApplicationsMenu.h"
#include "MyTerminationsMenu.h"
#include "TerminationDetailsMenu.h"
#include "ReviewInternshipListMenu.h"
#include "PendingTerminationsMenu.h"
#include "ReviewInternshipMenu.h"
#include "InternshipResultListMenu.h"
#include "InternshipResultMenu.h"
#include "MyResultsMenu.h"

#include "IHasPayload.h"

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

    MenuManager() : nextMenu(nullptr), navigationMode(NavigateRequestMode::NOTHING) {}
    ~MenuManager() = default;

    template <typename T, std::enable_if_t<std::is_base_of_v<IHasPayload, T>, int> = 0>
    void NavigateMenu(std::shared_ptr<Payload> payload);

    template <typename T, std::enable_if_t<!std::is_base_of_v<IHasPayload, T>, int> = 0>
    void NavigateMenu();

    template <typename T, std::enable_if_t<std::is_base_of_v<IHasPayload, T>, int> = 0>
    void NavigateReplacementMenu(std::shared_ptr<Payload> payload);

    template <typename T, std::enable_if_t<!std::is_base_of_v<IHasPayload, T>, int> = 0>
    void NavigateReplacementMenu();

    void BackMenu();

public:
    bool IsRequested() const { return navigationMode != NavigateRequestMode::NOTHING; }
    bool HasPreviousMenu() const { return menuStack.size() > 1; }

public:
    void DoRequestedNavigation();

private:
    std::stack<std::shared_ptr<Menu>> menuStack;

    std::shared_ptr<Menu> nextMenu;
    NavigateRequestMode navigationMode;
};