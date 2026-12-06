#pragma once

#include "Menu.h"

class CommissionMemberPanel : public Menu
{
public:
    void OnInit() override;
    void OnShowTitle() override;

private:
    void Logout();
};