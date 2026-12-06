#pragma once

#include "Menu.h"

#include "Helper/HasApplicationFields/HasApplicationFields.h"
#include "Helper/HasListing/HasListing.h"

#include "InternshipManager.h"

class EditReturnedApplicationsMenu : public virtual Menu, private HasApplicationFields, private HasListing<InternshipApplicationListData, InternshipManagerErrorCodes>
{
public:
    EditReturnedApplicationsMenu() : Menu() {}

    void OnInit() override;
    void OnShowTitle() override;

    void OnShowContent() override;
};