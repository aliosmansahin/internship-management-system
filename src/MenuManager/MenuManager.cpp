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

        bool hasPrev = !menuStack.empty();

        menuStack.push(nextMenu);

        nextMenu->ResetInteractions(hasPrev);
        nextMenu->Init();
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
            bool hasPrev = menuStack.size() > 1; // Previous of previous exists

            std::shared_ptr<Menu> menu = menuStack.top();

            menu->ResetInteractions(hasPrev);
            menu->Init();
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