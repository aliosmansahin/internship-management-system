#pragma once

#include "Menu.h"

#include "Helper/HasListing/HasListing.h"
#include "InternshipTerminationListData.h"
#include "TestCodes.h"

class InternshipTerminationMenu : public virtual Menu, private HasListing<InternshipTerminationListData, InternshipManagerErrorCodes>
{
public:
    void OnInit() override;
    void OnShowTitle() override;

    void OnShowContent() override;
};