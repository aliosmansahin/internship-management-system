#pragma once

#include "Menu.h"

#include "Helper/HasListing/HasListing.h"

#include "TestCodes.h"

#include "InternshipReviewListData.h"

class ReviewInternshipListMenu : public virtual Menu, private HasListing<InternshipReviewListData, InternshipManagerErrorCodes>
{
public:
    void OnInit() override;
    void OnShowTitle() override;

    void OnShowContent() override;
};