#include "MenuManager.h"

template <typename T>
void MenuManager::ShowMenu()
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    T *menu = new T();

    menu->Init();
    menu->Show();
}

template void MenuManager::ShowMenu<HomeMenu>();
template void MenuManager::ShowMenu<StudentLogin>();