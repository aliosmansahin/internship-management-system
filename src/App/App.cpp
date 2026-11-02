#include "App.h"

bool App::Run()
{
    MenuManager::GetInstance().NavigateMenu<HomeMenu>();
    while (MenuManager::GetInstance().IsRequested())
        MenuManager::GetInstance().DoRequestedNavigation();

    return true;
}