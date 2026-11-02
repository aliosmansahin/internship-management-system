#pragma once

#include "Menu.h"

class CommissionMemberLogin : public Menu
{
public:
    CommissionMemberLogin() : Menu() {}

    void Init() override;
    void ShowTitle() override;

private:
    void Login();
};