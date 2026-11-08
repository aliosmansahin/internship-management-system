#pragma once

#include "Menu.h"
#include "HasPayload.h"

#include "InternshipApplicationDetailsPayload.h"
#include "InternshipApplicationData.h"

class ApplicationDetailsMenu : public Menu, public HasPayload<InternshipApplicationDetailsPayload>
{
public:
    ApplicationDetailsMenu() : Menu(), succeedToGetApplication(false) {}

public:
    void OnInit() override;
    void OnShowTitle() override;
    void OnShowContent() override;

private:
    InternshipApplicationData application;
    bool succeedToGetApplication;
};