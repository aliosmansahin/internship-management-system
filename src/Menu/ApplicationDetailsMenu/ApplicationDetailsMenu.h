#pragma once

#include "Menu.h"
#include "HasPayload.h"

#include "InternshipApplicationDetailsPayload.h"

class ApplicationDetailsMenu : public Menu, public HasPayload<InternshipApplicationDetailsPayload>
{
public:
    ApplicationDetailsMenu() : Menu() {}

public:
    void OnInit() override;
    void OnShowTitle() override;
};