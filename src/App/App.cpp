#include "App.h"

bool App::Run()
{
    InternshipManager::GetInstance(); // To trigger constructor, guarantee all data will be loaded before all logic
    // MenuManager::GetInstance().NavigateMenu<HomeMenu>();
    // while (MenuManager::GetInstance().IsRequested())
    //     MenuManager::GetInstance().DoRequestedNavigation();

    return true;
}