#pragma once

#include <functional>
#include <string>

struct EditableField
{
    int id;
    std::string label;
    std::function<void()> printValue;
    std::function<void()> editField;
};