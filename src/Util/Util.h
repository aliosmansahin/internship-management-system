#pragma once

#include <utility>
#include <string_view>
#include <cstddef>
#include <algorithm>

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
        if (c >= 'A' && c <= 'Z')
            return static_cast<char>(c + ('a' - 'A'));
        return c;
    }

    /* 
        Ascii space checker
        isspace function does not support for constexpr
    */
    constexpr bool IsSpaceAscii(char c) noexcept
    {
        return c == ' ' || c == '\t' || c == '\n' ||
            c == '\r' || c == '\f' || c == '\v';
    }

    /*
        Ascii digit checker
        isdigit function does not support for constexpr
    */
    constexpr bool IsDigit(char c) noexcept
    {
        return c >= 48 && c <= 57;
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

    /*
        This function checks the string if it is blank with considering white-spaces
    */
    constexpr bool IsBlank(std::string_view str) noexcept
    {
        for (const auto& c : str) {
            if (!IsSpaceAscii(c))
                return false;
        }

        return true;
    }
}
