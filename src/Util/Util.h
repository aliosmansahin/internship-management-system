#pragma once

#include <utility>
#include <string_view>
#include <cstddef>

/*
    Stores some functions that might be useful around the code
*/
namespace Util
{
    /*
        Ascii to lower
        tolower function does not support for constexpr
    */
    constexpr char ToLowerAscii(char c) noexcept
    {
        if (c >= 'A' && c < 'Z')
            return static_cast<char>(c + ('a' - 'A'));
        return c;
    }

    /*
        This function compares two strings without considering capitalization.
        Return true if they equals, otherwise false.
    */
    constexpr bool DeepCompare(std::string_view a, std::string_view b) noexcept
    {
        if (a.length() != b.length())
            return false;

        std::size_t lengthOfControl = a.length();

        for (std::size_t i = 0; i < lengthOfControl; ++i) {
            if (ToLowerAscii(a[i]) != ToLowerAscii(b[i]))
                return false;
        }

        return true;
    }
}
