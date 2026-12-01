#include <utils/include.hpp>

using namespace geode::prelude;

namespace nwo5::utils {
    size_t stringCount(std::string_view string, std::string_view substr) {
        size_t count = 0;

        for (auto i = string.find(substr); i != std::string::npos; i = string.find(substr, ++i)) {
            count++;
        }

        return count;
    }
    size_t stringCountIndependent(std::string_view string, std::string_view substr) {
        size_t count = 0;
        const auto size = substr.size();

        for (auto i = string.find(substr); i != std::string::npos; i = string.find(substr, i + size)) {
            count++;
        }

        return count;
    }
    size_t stringCount(std::string_view string, char substr) {
        return string::count(string, substr);
    }
}