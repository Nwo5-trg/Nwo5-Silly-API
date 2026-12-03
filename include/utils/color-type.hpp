#pragma once

#include "../export.hpp"
#include "color.hpp"

// the enum stuff is mainly template fun not rly for actual usage cuz of intellisense
namespace nwo5::utils {
    namespace impl {
        template<cocos2d::ccColor4B RGB>
        struct ConstexprColor {    
            template<IsColorHSV T = cocos2d::ccColor3B>
            static constexpr auto to() {
                return color_cast<T>(RGB);
            }
            constexpr operator cocos2d::ccColor3B() const {
                return to<cocos2d::ccColor3B>();
            }
            constexpr operator cocos2d::ccColor4B() const {
                return to<cocos2d::ccColor4B>();
            }
            constexpr operator cocos2d::ccColor4F() const {
                return to<cocos2d::ccColor4F>();
            }
            constexpr operator SillyHSV() const {
                return to<SillyHSV>();
            }

            constexpr auto operator*() const {
                return to();
            }
        };
    }

    struct Col {
    private:
        float r, g, b, a;
    public:
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{0, 0, 0, 0 }> Clear;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{0, 0, 0, 255 }> Black;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{255, 255, 255, 255 }> White;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{100, 63, 50, 255 }> Brown;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{166, 166, 166, 255 }> {
            constexpr operator geode::CircleBaseColor() const {
                return geode::CircleBaseColor::Gray;
            }
            constexpr operator geode::AccountBaseColor() const {
                return geode::AccountBaseColor::Gray;
            }
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::Gray;
            }
        } Gray;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{200, 200, 200, 255 }> LightGray;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{100, 100, 100, 255 }> {
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::DarkGray;
            }
        } DarkGray;
        static constexpr  impl::ConstexprColor<cocos2d::ccColor4B{ 255, 127, 127, 255 }> LightRed;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{255, 0, 0, 255 }> {
            constexpr operator geode::CircleBaseColor() const {
                return geode::CircleBaseColor::Red;
            }
        } Red;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{ 127, 0, 0, 255 }> DarkRed;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{255, 192, 127, 255 }> LightOrange;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{255, 127, 0, 255 }> {
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::Orange;
            }
        } Orange;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{127, 63, 0, 255 }> DarkOrange;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{255, 150, 127, 255 }> {
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::Salmon;
            }
        } Salmon;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{255, 255, 127, 255 }> LightYellow;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{255, 255, 0, 255 }> Yellow;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{127, 127, 0, 255 }> DarkYellow;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{255, 200, 0, 255 }> Gold;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{127, 255, 127, 255 }> LightGreen;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{63, 255, 63, 255 }> {
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::BrightGreen;
            }
        } BrightGreen;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{0, 255, 0, 255 }> {
            constexpr operator geode::CircleBaseColor() const {
                return geode::CircleBaseColor::Green;
            }
            constexpr operator geode::CrossBaseColor() const {
                return geode::CrossBaseColor::Green;
            }
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::Green;
            }
            constexpr operator geode::CategoryBaseColor() const {
                return geode::CategoryBaseColor::Green;
            }
        } Green;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{0, 192, 0, 255 }> {
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::DimGreen;
            }
        } DimGreen;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{0, 127, 0, 255 }> DarkGreen;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{0, 200, 192, 255 }> {
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::Teal;
            }
        } Teal;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{127, 127, 255, 255 }> {
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::LightBlue;
            }
        } LightBlue;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{0, 200, 255, 255 }> {
            constexpr operator geode::CircleBaseColor() const {
                return geode::CircleBaseColor::Cyan;
            }
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::Cyan;
            }
        } Cyan;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{127, 150, 255, 255 }> {
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::Aqua;
            }
        } Aqua;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{0, 0, 255, 255 }> {
            constexpr operator geode::CircleBaseColor() const {
                return geode::CircleBaseColor::Blue;
            }
            constexpr operator geode::AccountBaseColor() const {
                return geode::AccountBaseColor::Blue;
            }
            constexpr operator geode::LeaderboardBaseColor() const {
                return geode::LeaderboardBaseColor::Blue;
            }
        } Blue;
        static constexpr impl::ConstexprColor<cocos2d::ccColor4B{0, 0, 127, 255 }> DarkBlue;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{50, 80, 100, 255 }> {
            constexpr operator geode::CircleBaseColor() const {
                return geode::CircleBaseColor::DarkAqua;
            }
        } DarkAqua;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{200, 63, 255, 255 }> {
            constexpr operator geode::AccountBaseColor() const {
                return geode::AccountBaseColor::Purple;
            }
        } Purple;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{80, 63, 80, 255 }> {
            constexpr operator geode::CircleBaseColor() const {
                return geode::CircleBaseColor::DarkPurple;
            }
        } DarkPurple;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{255, 100, 255, 255 }> {
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::Magenta;
            }
        } Magenta;
        static constexpr struct : impl::ConstexprColor<cocos2d::ccColor4B{255, 150, 200, 255 }> {
            constexpr operator geode::CircleBaseColor() const {
                return geode::CircleBaseColor::Pink;
            }
            constexpr operator geode::EditorBaseColor() const {
                return geode::EditorBaseColor::Pink;
            }
        } Pink;

        constexpr Col(float r, float g, float b, float a = 255.0f)
            : r(r), g(g), b(b), a(a) {}
        constexpr Col()
            : r(0.0f), g(0.0f), b(0.0f), a(255.0f) {}
        constexpr auto to3B() const {
            return cocos2d::ccColor3B{
                static_cast<GLubyte>(std::clamp(r, 0.0f, 255.0f)),
                static_cast<GLubyte>(std::clamp(g, 0.0f, 255.0f)),
                static_cast<GLubyte>(std::clamp(b, 0.0f, 255.0f))
            };
        }
        constexpr operator cocos2d::ccColor3B() const {
            return to3B();
        }
        constexpr auto to4B() const {
            return cocos2d::ccColor4B{
                static_cast<GLubyte>(std::clamp(r, 0.0f, 255.0f)),
                static_cast<GLubyte>(std::clamp(g, 0.0f, 255.0f)),
                static_cast<GLubyte>(std::clamp(b, 0.0f, 255.0f)),
                static_cast<GLubyte>(std::clamp(a, 0.0f, 255.0f))
            };
        }
        constexpr operator cocos2d::ccColor4B() const {
            return to4B();
        }
        constexpr auto to4F() const {
            return cocos2d::ccColor4F{
                std::clamp(r, 0.0f, 1.0f),
                std::clamp(g, 0.0f, 1.0f),
                std::clamp(b, 0.0f, 1.0f),
                std::clamp(a, 0.0f, 1.0f)
            };
        }
        constexpr operator cocos2d::ccColor4F() const {
            return to4F();
        }
        constexpr auto toHSV() const {
            return color_cast<SillyHSV>(to4F());
        }
        constexpr operator SillyHSV() const {
            return toHSV();
        }
    };
}