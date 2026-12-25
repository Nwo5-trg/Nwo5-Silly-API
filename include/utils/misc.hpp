#pragma once

#include "../export.hpp"

namespace nwo5::utils {
    /// ccmenuitemtoggler triggers callback before its actually toggled so
    SILLY_API_DLL bool isToggled(cocos2d::CCObject* toggler);
    /// geodes toggle with callback sets m_toggled incorrectly whcih causes issues with some callbacks, this fixes that
    SILLY_API_DLL void toggleWithCallback(cocos2d::CCObject* toggler, bool on);

    /// set your label to this scale or not idk fuck you
    /// @param font 0, is default, 1-59 are editor fonts, 60 is chat font, 61 is gold font
    /// @todo make this an enum
    SILLY_API_DLL float getFontScaling(int font);
    /// texture to make ur cclabelbmfonts out of or smth
    /// @todo smth smth optimize cuz this is slow asf
    SILLY_API_DLL std::string getFontString(int font);

    /// ccobject dummy, useful for calling callbacks that require their sender to have a tag
    class SILLY_API_DLL CCTag final : public cocos2d::CCObject {
    public:
        static CCTag* create(int tag = cocos2d::kCCNodeTagInvalid);
    };

    /// better than cckeyboarddispatcher (for mac anyway cuz ctrl isnt confused for super, if thers bugs in other platforms lmk)
    /// @note modifier & KeyboardModifier::None being true always returns false
    /// @note KeyboardModifier::Super is always false on non mac platforms (atleast i think it should b since cmd always gets passed as false in cckeyboarddispatcher)
    /// @returns if all passed modifers are down
    SILLY_API_DLL bool modifierDown(geode::KeyboardModifier modifier);

    SILLY_API_DLL bool weightedFuzzyMatch(geode::ZStringView str, geode::ZStringView query, double wight, double& out);

    template<typename T>
    T random(T min, T max) {
        return geode::utils::random::generate(min, max);
    }
    /// random but inclusive
    template<typename T>
    requires std::is_integral_v<T>
    T random(T min, T max) {
        // cant exactly cahnge the random generator to also work for int max or wtv but good enough
        return geode::utils::random::generate(min, std::min(max, std::numeric_limits<T>::max() - static_cast<T>(1)) + static_cast<T>(1));
    }

    template<typename Callback>
    void setupKeybind(cocos2d::CCNode* node, std::string keybind, Callback&& callback, int priority = geode::Priority::Normal) {
        // no string_view 3:
        node->addEventListener(geode::KeybindSettingPressedEventV3(geode::Mod::get(), std::move(keybind)), std::forward<Callback>(callback), priority);
    }

    template<typename T>
    requires std::same_as<T, geode::KeyboardInputData>
    auto dataInfo(const T& data) {
        struct {
            const T& data;

            bool down() const {
                return data.action != geode::KeyboardInputData::Action::Release;
            }
            bool repeat() const {
                return data.action == geode::KeyboardInputData::Action::Repeat;
            }
            bool ctrl() const {
                return data.modifiers & geode::KeyboardModifier::Control;
            }
            bool alt() const {
                return data.modifiers & geode::KeyboardModifier::Alt;
            }
            bool shift() const {
                return data.modifiers & geode::KeyboardModifier::Shift;
            }
            bool super() const {
                return data.modifiers & geode::KeyboardModifier::Super;
            }
            
        } wrapper{data};
        
        return wrapper;
    }
    template<typename T>
    requires std::same_as<T, geode::MouseInputData>
    auto dataInfo(const T& data) {
        struct {
            const T& data;

            bool down() const {
                return data.action == geode::MouseInputData::Action::Press;
            }

            bool leftButton() const {
                return data.button == geode::MouseInputData::Button::Left;
            }
            bool rightButton() const {
                return data.button == geode::MouseInputData::Button::Right;
            }
            bool middleButton() const {
                return data.button == geode::MouseInputData::Button::Middle;
            }
        } wrapper{data};
        
        return wrapper;
    }

    /// convert between numbers and enums
    /// @note i dont guarantee safty i js guarantee the compiler stfu
    template<typename After, typename Before>
    requires (std::is_arithmetic_v<After> || std::is_scoped_enum_v<After>) && (std::is_arithmetic_v<Before> || std::is_scoped_enum_v<Before>)
    constexpr After enum_cast(Before val) noexcept {
        if constexpr (std::is_scoped_enum_v<Before>) {
            return static_cast<After>(std::to_underlying(val));
        }
        else {
            return static_cast<After>(val);
        }
    }

    constexpr cocos2d::CCRect rectOverlap(const cocos2d::CCRect& a, const cocos2d::CCRect& b) noexcept {
        const cocos2d::CCPoint pointA{std::max(a.getMinX(), b.getMinX()), std::max(a.getMinY(), b.getMinY())};
        const cocos2d::CCPoint pointB{std::min(a.getMaxX(), b.getMaxX()), std::min(a.getMaxY(), b.getMaxY())};

        if (pointB.x > pointA.x && pointB.y > pointA.y) {
            return cocos2d::CCRect{pointA, pointB - pointA};
        }

        return cocos2d::CCRectZero;
    }

    constexpr cocos2d::CCPoint getLineCut(cocos2d::CCPoint start, cocos2d::CCRect rect) noexcept {
        const auto direction = ((rect.origin + rect.size / 2) - start);
        auto intersection = start + direction;
        float cutAt = 1.0f;

        for (float edge : {rect.getMinX(), rect.getMaxX()}) {
            if (!direction.x) {
                continue;
            }

            const auto t = (edge - start.x) / direction.x;
            const auto y = start.y + t * direction.y;

            if (t >= 0.0f && t <= 1.0f && y >= rect.getMinY() && y <= rect.getMaxY() && t < cutAt) {
                intersection = cocos2d::CCPoint{edge, y};
                cutAt = t;
            }
        }

        for (float edge : {rect.getMinY(), rect.getMaxY()}) {
            if (!direction.y) {
                continue;
            }

            const auto t = (edge - start.y) / direction.y;
            const auto x = start.x + t * direction.x;

            if (t >= 0.0f && t <= 1.0f && x >= rect.getMinX() && x <= rect.getMaxX() && t < cutAt) {
                intersection = cocos2d::CCPoint{x, edge};
                cutAt = t;
            }
        }

        return intersection;
    }

    constexpr uint32_t hashInt(uint32_t val, uint32_t offset = 0) noexcept {
        val ^= offset + 0x9e3779b9;
        val = (val ^ 61) ^ (val >> 16);
        val += (val << 3);
        val ^= (val >> 4);
        val *= 0x27d4eb2d;
        val ^= (val >> 15);
        
        return val;
    }

    /// inclusive min/max
    constexpr size_t nextIndex(size_t index, size_t max, size_t min = 0) noexcept {
        return index >= max ? min : index + 1;
    }
    /// inclusive min/max
    constexpr size_t prevIndex(size_t index, size_t max, size_t min = 0) noexcept {
        return index <= min ? max : index - 1;
    }
    constexpr size_t stepIndex(bool up, size_t index, size_t max, size_t min = 0) noexcept {
        return up ? nextIndex(index, max, min) : prevIndex(index, max, min);
    }

    // very unnecessary template shenanigans but fun :33333

    template<typename T>
    concept IsCCVec2 = requires (T vec2) { // ccvertex/ccpoint exist
        requires std::same_as<decltype(vec2.x), decltype(vec2.y)>;
    };

    template<IsCCVec2 T>
    constexpr auto ccMax(const T& vec2) noexcept {
        return (vec2.x > vec2.y) ? vec2.x : vec2.y;
    }
    constexpr auto ccMax(const cocos2d::CCSize& size) noexcept {
        return (size.width > size.height) ? size.width : size.height;
    }
    template<IsCCVec2 T>
    constexpr auto ccMin(const T& vec2) noexcept {
        return (vec2.x < vec2.y) ? vec2.x : vec2.y;
    }
    constexpr auto ccMin(const cocos2d::CCSize& size) noexcept {
        return (size.width < size.height) ? size.width : size.height;
    }
    template<IsCCVec2 T>
    constexpr auto ccAdd(const T& a, const T& b) noexcept {
        return T{a.x + b.x, a.y + b.y};
    }
    constexpr auto ccAdd(const cocos2d::CCSize& a, const cocos2d::CCSize& b) noexcept {
        return cocos2d::CCSize{a.width + b.width, a.height + b.height};
    }
    template<IsCCVec2 T>
    constexpr auto ccAdd(const T& a, const decltype(T::x)& s) noexcept {
        return T{a.x + s, a.y + s};
    }
    constexpr auto ccAdd(const cocos2d::CCSize& a, const decltype(cocos2d::CCSize::width)& s) noexcept {
        return cocos2d::CCSize{a.width + s, a.height + s};
    }
    template<IsCCVec2 T>
    constexpr auto ccSub(const T& a, const T& b) noexcept {
        return T{a.x - b.x, a.y - b.y};
    }
    constexpr auto ccSub(const cocos2d::CCSize& a, const cocos2d::CCSize& b) noexcept {
        return cocos2d::CCSize{a.width - b.width, a.height - b.height};
    }
    template<IsCCVec2 T>
    constexpr auto ccSub(const T& a, const decltype(T::x)& s) noexcept {
        return T{a.x - s, a.y - s};
    }
    constexpr auto ccSub(const cocos2d::CCSize& a, const decltype(cocos2d::CCSize::width)& s) noexcept {
        return cocos2d::CCSize{a.width - s, a.height - s};
    }
    template<IsCCVec2 T>
    constexpr auto ccMul(const T& a, const T& b) noexcept {
        return T{a.x * b.x, a.y * b.y};
    }
    constexpr auto ccMul(const cocos2d::CCSize& a, const cocos2d::CCSize& b) noexcept {
        return cocos2d::CCSize{a.width * b.width, a.height * b.height};
    }
    template<IsCCVec2 T>
    constexpr auto ccMul(const T& a, const decltype(T::x)& s) noexcept {
        return T{a.x * s, a.y * s};
    }
    constexpr auto ccMul(const cocos2d::CCSize& a, const decltype(cocos2d::CCSize::width)& s) noexcept {
        return cocos2d::CCSize{a.width * s, a.height * s};
    }
    template<IsCCVec2 T>
    constexpr auto ccDiv(const T& a, const T& b) noexcept {
        return T{a.x / b.x, a.y / b.y};
    }
    constexpr auto ccDiv(const cocos2d::CCSize& a, const cocos2d::CCSize& b) noexcept {
        return cocos2d::CCSize{a.width / b.width, a.height / b.height};
    }
    template<IsCCVec2 T>
    constexpr auto ccDiv(const T& a, const decltype(T::x)& s) noexcept {
        return T{a.x / s, a.y / s};
    }
    constexpr auto ccDiv(const cocos2d::CCSize& a, const decltype(cocos2d::CCSize::width)& s) noexcept {
        return cocos2d::CCSize{a.width / s, a.height / s};
    }
}