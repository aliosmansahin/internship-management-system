#pragma once

#include <string>
#include <functional>
#include <vector>

#include "Menu.h"

#include "Date.h"

#include "DTO/InternshipApplicationData.h"

struct EditableField
{
    int id;
    std::string label;
    std::function<void()> printValue;
    std::function<void()> editField;
};

enum class HasApplicationFieldsMode
{
    UPDATE,
    CREATE,
};

/*
    This is a helper class to give menus, application creation and editing with input fields
*/

class HasApplicationFields : private virtual Menu
{
public:
    /* Consider making it protected */
    HasApplicationFields() = default;
    virtual ~HasApplicationFields() = default;

protected:
    void InitHasApplicationFields(HasApplicationFieldsMode mode);

protected:
    void ConfirmInputs();
    void ConfirmInputsForCreating();
    void ConfirmInputsForUpdating();

    /* ignoreWarnings passes the warnings ui */
    void HandleApplicationByMode(bool ignoreWarnings = false); // This is the base function to call CreateApplication or UpdateApplication by currentMode
    void CreateApplication(bool ignoreWarnings);
    void UpdateApplication(bool ignoreWarnings);

    void EditApplicationFields();
    void MakeApplicationFieldGroup();

protected:
    void PrintFields();
    void GetFields(); // NOTE: This works in the UPDATE mode too, but at most cases we will use it with CREATE mode - This gets the all initial field values
    void SetFields(const InternshipApplicationData& data); // This sets all fields with the data given

private:
    HasApplicationFieldsMode currentMode;

private:
    std::vector<EditableField> fields;

private:
    unsigned long long id; // NOTE: Only used on the UPDATE mode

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