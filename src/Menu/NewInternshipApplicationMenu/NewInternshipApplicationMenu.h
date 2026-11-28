#pragma once

#include "Menu.h"

struct EditableField {
    int id;
    std::string label;
    std::function<void()> printValue;
    std::function<void()> editField;
};

class NewInternshipApplicationMenu : public Menu
{
public:
    void OnInit() override;
    void OnShowTitle() override;

private:
    void GetApplicationInputs();

    void ConfirmForInputs();

    void CreateApplication();
    void EditApplication();
    void MakeApplicationFieldGroup();

private:
    void PrintFields();
    void GetFields();

private:
    std::vector<EditableField> fields;

private:

    std::string firmName;
    std::string firmAddress;
    std::string serviceField;
    unsigned long long phoneNumber;
    std::string email;
    std::string website;

    std::string authorizedPersonFullname;
    std::string authorizedPersonDuty;
    std::string authorizedPersonEmail;
    std::string authorizedPersonTitle;

    bool rdActivityStatus;
    bool saturdayWorkStatus;

    Date internshipStart;
    Date internshipEnd;
    int requestedDays;
};