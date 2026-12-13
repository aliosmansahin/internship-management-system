#pragma once

#include "Menu.h"
#include "HasPayload.h"

#include "InternshipApplicationDetailsPayload.h"
#include "InternshipApplicationData.h"

#include "Helper/HasApplicationFields/HasApplicationFields.h"

class ApplicationDetailsMenu : public virtual Menu, public HasPayload<InternshipApplicationDetailsPayload>, private HasApplicationFields
{
public:
    ApplicationDetailsMenu() : Menu(25), succeedToGetApplication(false) {}

public:
    void OnInit() override;
    void OnShowTitle() override;
    void OnShowContent() override;

    void ApproveInternshipApplication();
    void ReturnInternshipApplication();

private:
    void RecursiveReturnInternshipApplication(const std::string &rr); // Called from the ReturnInternshipApplication after getting the user input for rejection reason (rr)

private:
    InternshipApplicationData data;
    bool succeedToGetApplication;
};
