#pragma once

#include "Menu.h"

#include "Helper/HasListing/HasListing.h"
#include "InternshipManager.h"

class MyApplicationsMenu : public virtual Menu, private HasListing<InternshipApplicationListData, InternshipManagerErrorCodes>
{
public:
    MyApplicationsMenu() : Menu() {}

    void OnInit() override;
    void OnShowTitle() override;

    void OnShowContent() override;
};