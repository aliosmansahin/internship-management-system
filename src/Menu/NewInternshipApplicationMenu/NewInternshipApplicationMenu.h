#pragma once

#include "Menu.h"

#include "Helper/HasApplicationFields/HasApplicationFields.h"

class NewInternshipApplicationMenu : public virtual Menu, private HasApplicationFields
{
public:
    void OnInit() override;
    void OnShowTitle() override;

private:
    void GetApplicationInputs();
};