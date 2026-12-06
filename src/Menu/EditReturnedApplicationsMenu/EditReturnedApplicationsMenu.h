#pragma once

#include "Menu.h"

#include "Helper/HasApplicationFields/HasApplicationFields.h"

class EditReturnedApplicationsMenu : public virtual Menu, private HasApplicationFields
{
public:
    EditReturnedApplicationsMenu() : Menu() {}

    void OnInit() override;
    void OnShowTitle() override;
};