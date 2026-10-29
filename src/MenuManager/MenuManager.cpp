#include "MenuManager.h"

template <typename T>
void MenuManager::NavigateMenu()
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    std::shared_ptr<Menu> menu = std::make_shared<T>(!menuStack.empty());

    menuStack.push(menu);

    menu->Init();
    menu->Show();
}

template <typename T>
void MenuManager::NavigateReplacementMenu()
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    {
        std::shared_ptr<Menu> oldMenu = menuStack.top();

        // TODO: oldMenu->Close()

        menuStack.pop();
    }

    {
        std::shared_ptr<Menu> menu = std::make_shared<T>(!menuStack.empty());

        menuStack.push(menu);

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
        std::shared_ptr<Menu> menu = menuStack.top();

        menu->Init();
        menu->Show();
    }
}

template void MenuManager::NavigateMenu<HomeMenu>();
template void MenuManager::NavigateMenu<StudentLogin>();