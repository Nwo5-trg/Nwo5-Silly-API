#pragma once

#include "../export.hpp"

namespace nwo5::utils {
    /// count how many instances of a substr appear in str
    /// for str "aaaa" and substr "aa", 3 will be outputed
    SILLY_API_DLL size_t stringCount(std::string_view string, std::string_view substr);
    /// count how many *independent* instances of a substr appear in str
    /// for str "aaaa" and substr "aa", 2 will be outputed
    SILLY_API_DLL size_t stringCountIndependent(std::string_view string, std::string_view substr);
    /// the geode util
    SILLY_API_DLL size_t stringCount(std::string_view string, char substr);

    template<typename T>
    requires std::is_floating_point_v<T>
    std::string formatFloat(T val, int precision = 4) {
        if (!precision) {
            return std::to_string(static_cast<long>(std::round(val)));
        }
        
        auto str = geode::utils::numToString(val, precision);
        
        if (str.find('.') != std::string::npos) {
            if (const auto end = str.find_last_not_of('0'); end != std::string::npos) {
                str.erase(end + 1);
            }

            if (str.ends_with('.')) {
                str.pop_back();
            }
        }

        return str;
    }
}