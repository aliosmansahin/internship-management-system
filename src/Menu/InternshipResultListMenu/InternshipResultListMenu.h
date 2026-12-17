#pragma once

#include "Menu.h"

#include "Helper/HasListing/HasListing.h"

#include "InternshipResultListData.h"

#include "TestCodes.h"

class InternshipResultListMenu : public virtual Menu, private HasListing<InternshipResultListData, InternshipManagerErrorCodes>
{
public:
    void OnInit() override;
    void OnShowTitle() override;

    void OnShowContent() override;
};