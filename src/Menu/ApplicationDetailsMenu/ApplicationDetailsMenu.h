#pragma once

#include <iomanip>

#include "Menu.h"
#include "HasPayload.h"

#include "InternshipApplicationDetailsPayload.h"
#include "InternshipApplicationData.h"

#include "Helper/HasApplicationFields/HasApplicationFields.h"

class ApplicationDetailsMenu : public virtual Menu, public HasPayload<InternshipApplicationDetailsPayload>, private HasApplicationFields
{
public:
    ApplicationDetailsMenu() : Menu(), succeedToGetApplication(false), labelWidth(25) {}

public:
    void OnInit() override;
    void OnShowTitle() override;
    void OnShowContent() override;

    void ApproveInternshipApplication();
    void ReturnInternshipApplication();

private:
    void RecursiveReturnInternshipApplication(const std::string &rr); // Called from the ReturnInternshipApplication after getting the user input for rejection reason (rr)

private:
    template <typename T>
    void WriteField(const std::string &title, const T &value, int titleWidth, const std::string &suffix = "", bool is_right = false);

private:
    InternshipApplicationData data;
    bool succeedToGetApplication;

    const int labelWidth;
};

template <typename T>
inline void ApplicationDetailsMenu::WriteField(const std::string &title, const T &value, int titleWidth, const std::string &suffix, bool is_right)
{
    std::cout << std::setw(titleWidth) << (is_right ? std::right : std::left) << title << ": " << value;

    if (!suffix.empty())
        std::cout << " " << suffix;

    std::cout << std::endl;
}
