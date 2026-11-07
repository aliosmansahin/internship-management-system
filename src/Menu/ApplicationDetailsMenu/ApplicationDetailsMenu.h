#pragma once

#include "Menu.h"
#include "HasPayload.h"

#include "InternshipApplicationDetailsPayload.h"

class InternshipApplication; // Forward declaration

class ApplicationDetailsMenu : public Menu, public HasPayload<InternshipApplicationDetailsPayload>
{
public:
    ApplicationDetailsMenu() : Menu(), application(nullptr) {}

public:
    void OnInit() override;
    void OnShowTitle() override;
    void OnShowContent() override;

private:
    InternshipApplication *application; // nullptr status will be used to show error message
};