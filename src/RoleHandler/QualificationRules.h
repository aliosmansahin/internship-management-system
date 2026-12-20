#include <cstddef>
#include <string_view>
#include <utility>

namespace QualificationRoles::Helper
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
        Return true if they equals, otherwise false

        The common approach for this kind of method is that
        locating it outside and wrapping it by an "util" namespace.
        But we deep comparing strings only here so we are keeping it here.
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

/*
    A span-like container implementation on C++17
    It only holds the array address and size,
    thats because the data we are defining below is global and calculated compile-time.
    Also this class is calculated compile-time (Contains method might not depends on the calling)
*/
class RoleList {
public:
    template <std::size_t N>
    constexpr RoleList(const std::string_view(&data)[N]) noexcept
        : data(data), size(N) {}

    constexpr bool Contains(std::string_view role) const noexcept
    {
        for (std::size_t i = 0; i < size; ++i)
        {
            if (QualificationRoles::Helper::DeepCompare(role, data[i]))
                return true;
        }
        return false;
    }

private:
    const std::string_view* data;
    std::size_t size;
};

namespace QualificationRoles
{
    using RolesByMajor = std::pair<std::string_view, RoleList>;

    inline constexpr std::string_view computerEngineering[] = {
        "Bilgisayar Muhendisi",
        "Yazilim Muhendisi",
        "Elektronik Muhendisi",
        "Elektrik-Elektronik Muhendisi",
        "Elektronik-Haberlesme Muhendisi"
    };

    inline constexpr RolesByMajor rolesByMajor[] = {
        { "Bilgisayar Muhendisligi", computerEngineering }
    };
}
