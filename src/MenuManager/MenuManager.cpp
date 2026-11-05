#include "MenuManager.h"

template <typename T>
void MenuManager::NavigateMenu()
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    nextMenu = std::make_shared<T>();
    navigationMode = NavigateRequestMode::NORMAL;
}

template <typename T>
void MenuManager::NavigateReplacementMenu()
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    nextMenu = std::make_shared<T>();
    navigationMode = NavigateRequestMode::REPLACEMENT;
}

void MenuManager::BackMenu()
{
    if (menuStack.empty())
        return;

    nextMenu = nullptr;
    navigationMode = NavigateRequestMode::BACK;
}

void MenuManager::DoRequestedNavigation()
{
    switch (navigationMode)
    {

    case NavigateRequestMode::REPLACEMENT:
    {
        while (!menuStack.empty())
        {
            std::shared_ptr<Menu> oldMenu = menuStack.top();

            // TODO: oldMenu->Close()

            menuStack.pop();
        }
    }

    case NavigateRequestMode::NORMAL:
    {
        navigationMode = NavigateRequestMode::NOTHING;

        menuStack.push(nextMenu);

        nextMenu->ResetInteractions();
        nextMenu->OnInit();
        nextMenu->Show();

        break;
    }

    case NavigateRequestMode::BACK:
    {
        navigationMode = NavigateRequestMode::NOTHING;

        if (menuStack.empty())
            return;

        {
            /* Remove the old one */
            std::shared_ptr<Menu> menu = menuStack.top();

            // TODO: Consider adding menu->Close()

            menuStack.pop();
        }

        if (menuStack.empty())
            return;

        {
            std::shared_ptr<Menu> menu = menuStack.top();

            menu->ResetInteractions();
            menu->OnInit();
            menu->Show();
        }
        break;
    }

    case NavigateRequestMode::NOTHING: // App termination!!!
        break;
    }
}

template void MenuManager::NavigateMenu<HomeMenu>();
template void MenuManager::NavigateMenu<StudentLogin>();
template void MenuManager::NavigateMenu<CommissionMemberLogin>();
template void MenuManager::NavigateMenu<NewInternshipApplicationMenu>();
template void MenuManager::NavigateMenu<MyApplicationsMenu>();

template void MenuManager::NavigateReplacementMenu<StudentPanel>();
template void MenuManager::NavigateReplacementMenu<HomeMenu>();