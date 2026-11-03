#pragma once

#include "Menu.h"

class CommissionMemberLogin : public Menu
{
public:
    CommissionMemberLogin() : Menu() {}

    void OnInit() override;
    void OnShowTitle() override;

private:
    void Login();
};