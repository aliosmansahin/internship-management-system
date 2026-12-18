#pragma once

#include <string>

/*
    Basically, a phone number is a string that each character is a digit.

    While we are getting input from user in menu, we can specify the input type.
    Thats because we are creating PhoneNumber class.
    In its constructor, we can check its validity, like the Date class.
    Being a class allows us to add country code like methods (But not used in this project right now)
*/

class PhoneNumber
{
public:
    PhoneNumber() : numberStr("") {}           // Just being able to define object without calling parametered constructor
    PhoneNumber(const std::string &numberStr); // Letting implicit instantiation

public:
    /* Formatted gets */
    std::string GetNumber() const { return numberStr; } // Returns 0XXXXXXXXXX (has no spaces)

private:
    std::string numberStr;
};