#pragma once

#include "Menu.h"

#include "Helper/HasListing/HasListing.h"

#include "InternshipManager.h"

class PendingApplicationMenu : public virtual Menu, private HasListing<InternshipApplicationListData, InternshipManagerErrorCodes>
{
public:
    void OnInit() override;
    void OnShowTitle() override;

    void OnShowContent() override;
};