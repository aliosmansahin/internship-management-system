#pragma once

#include "Menu.h"

#include "HasPayload.h"

#include "InternshipResultPayload.h"

#include "InternshipResultData.h"
#include "InternshipReviewData.h"

class InternshipResultMenu : public Menu, public HasPayload<InternshipResultPayload>
{
public:
    InternshipResultMenu() : Menu(25) {}

public:
    void OnInit() override;
    void OnShowTitle() override;
    void OnShowContent() override;

private:
    InternshipResultData resultData;
    InternshipReviewData reviewData; // This data will only be used with Commission Member sessions

private:
    bool succeedToGetResultData;
    bool succeedToGetReviewData;
};