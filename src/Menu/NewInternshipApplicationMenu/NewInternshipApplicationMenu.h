#pragma once

#include "Menu.h"

class NewInternshipApplicationMenu : public Menu
{
public:
    void OnInit() override;
    void OnShowTitle() override;

private:
    void CreateApplication();
};