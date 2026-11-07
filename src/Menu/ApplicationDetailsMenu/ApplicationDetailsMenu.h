#pragma once

#include "Menu.h"
#include "HasPayload.h"

class ApplicationDetailsMenu : public Menu, public HasPayload
{
public:
    ApplicationDetailsMenu() : Menu() {}

public:
    void OnInit() override;
    void OnShowTitle() override;
};