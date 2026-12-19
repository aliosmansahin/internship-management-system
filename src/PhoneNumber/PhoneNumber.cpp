#include "PhoneNumber.h"

#include <stdexcept>

PhoneNumber::PhoneNumber(const std::string &numberStr)
{
    std::string tempBuffer = numberStr; // Copy the number string to allow modifing it

    /*
        All type of phone numbers can be checked here.
        But only Türkiye numbers and likes are allowed

        All type of Türkiye numbers will be translated to 11 digit number : 0 (XXX) XXX XX XX
        (Number must have 10 or greater digits)

        +90 part will ve translated to 0
    */

    if (tempBuffer.length() < 10)
        throw std::invalid_argument("must have 10 or greater digits");

    // + 90 462 123 45 67

    /*
        Erase until length becomes 11
    */
    while (tempBuffer.length() > 11)
    {
        tempBuffer.erase(0, 1);
    }

    /* If the length == 10, add 0 begin */
    if (tempBuffer.length() == 10)
        tempBuffer.insert(tempBuffer.begin(), '0');

    for (const auto &digit : tempBuffer)
    {
        if (!std::isdigit(digit))
            throw std::invalid_argument("must be digit");
    }

    this->numberStr = tempBuffer; // Assign the cleared number string to class member
}
