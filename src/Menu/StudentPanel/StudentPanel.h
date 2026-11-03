#pragma once

#include "Menu.h"

class StudentPanel : public Menu
{
public:
    void OnInit() override;
    void OnShowTitle() override;

private:
    void Logout();
};