#pragma once

#include <iostream>

class Menu
{
public:
    virtual ~Menu() = default;

    virtual void Init() = 0;
    virtual void Show() = 0;

private:
};