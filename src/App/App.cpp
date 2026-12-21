#include "App.h"

bool App::Run()
{
    try
    {
        InternshipManager::GetInstance(); // To trigger constructor, guarantee all data will be loaded before all logic
        MenuManager::GetInstance().NavigateMenu<HomeMenu>();
        while (MenuManager::GetInstance().IsRequested())
            MenuManager::GetInstance().DoRequestedNavigation();
    }
    catch (const std::exception& e)
    {
        std::cout << "HATA: " << e.what() << std::endl;

        return false;
    }

    return true;
}