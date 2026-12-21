#include <string_view>

#include "Util.h"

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
            if (Util::DeepCompare(role, data[i]))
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
