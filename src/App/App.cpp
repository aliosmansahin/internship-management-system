#include "App.h"

bool App::Run()
{
    MenuManager::GetInstance().ShowMenu<HomeMenu>();

    return true;
}