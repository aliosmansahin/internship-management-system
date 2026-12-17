#pragma once

#include "Menu.h"

#include "HasPayload.h"

#include "InternshipApplicationDetailsPayload.h"

#include "InternshipApplicationData.h"
#include "InternshipTerminationData.h"

#include "InternshipReviewPayload.h"

class ReviewInternshipMenu : public virtual Menu, public HasPayload<InternshipReviewPayload>
{
public:
    ReviewInternshipMenu() : Menu(25) {}

public:
    void OnInit() override;
    void OnShowTitle() override;
    void OnShowContent() override;

private:
    void ReviewInternship();

private:
    InternshipApplicationData applicationData;
    InternshipTerminationData terminationData;

private:
    bool succeedToGetApplication;
    bool succeedToGetTermination;
};
