#pragma once

#include "Menu.h"

class MyApplicationsMenu : public Menu
{
public:
    MyApplicationsMenu() : Menu() {}

    void OnInit() override;
    void OnShowTitle() override;
};