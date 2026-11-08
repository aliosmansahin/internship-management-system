#pragma once

#include <iomanip>

#include "Menu.h"
#include "HasPayload.h"

#include "InternshipApplicationDetailsPayload.h"
#include "InternshipApplicationData.h"

class ApplicationDetailsMenu : public Menu, public HasPayload<InternshipApplicationDetailsPayload>
{
public:
    ApplicationDetailsMenu() : Menu(), succeedToGetApplication(false), labelWidth(25) {}

public:
    void OnInit() override;
    void OnShowTitle() override;
    void OnShowContent() override;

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
