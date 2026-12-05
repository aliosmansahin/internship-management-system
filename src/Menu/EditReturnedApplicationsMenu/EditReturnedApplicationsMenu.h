#pragma once

#include "Menu.h"

class EditReturnedApplicationsMenu : public Menu
{
public:
    EditReturnedApplicationsMenu() : Menu() {}

    void OnInit() override;
    void OnShowTitle() override;
};