#include "App.h"

bool App::Run()
{
    MenuManager::GetInstance().NavigateMenu<HomeMenu>();

    return true;
}