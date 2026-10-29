#include "MenuManager.h"

template <typename T>
void MenuManager::NavigateMenu()
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    bool hasPrev = !menuStack.empty();

    std::shared_ptr<Menu> menu = std::make_shared<T>();

    menuStack.push(menu);

    menu->ResetInteractions(hasPrev);
    menu->Init();
    menu->Show();
}

template <typename T>
void MenuManager::NavigateReplacementMenu()
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    while(!menuStack.empty()) {
        std::shared_ptr<Menu> oldMenu = menuStack.top();

        // TODO: oldMenu->Close()

        menuStack.pop();
    }

    {
        std::shared_ptr<Menu> menu = std::make_shared<T>();

        menuStack.push(menu);

        menu->ResetInteractions(false);
        menu->Init();
        menu->Show();
    }
}

void MenuManager::BackMenu()
{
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
}

template void MenuManager::NavigateMenu<HomeMenu>();
template void MenuManager::NavigateMenu<StudentLogin>();