#include <utils/include.hpp>

#define FTS_FUZZY_MATCH_IMPLEMENTATION
#include <Geode/external/fts/fts_fuzzy_match.h>


using namespace geode::prelude;

namespace nwo5::utils {
    bool isToggled(CCObject* toggler) {
        return !static_cast<CCMenuItemToggler*>(toggler)->m_toggled;
    }
    void toggleWithCallback(CCObject* toggler, bool on) {
        auto node = static_cast<CCMenuItemToggler*>(toggler);
        
        node->m_toggled = !on;
        node->toggleWithCallback(on);
    }

    float getFontScaling(int font) {
        if (font == 0) {
            return 1.0f;
        }
        else if (font <= 59) {
            return 0.75f;
        }
        else if (font == 60) {
            return 1.75f;
        }
        else {
            return 1.0f;
        }
    }
    std::string getFontString(int font) {
        if (font == 0) {
            return "bigFont.fnt";
        }
        else if (font <= 59) {
            return fmt::format("gjFont{}{}.fnt", font < 10 ? "0" : "", font);
        } 
        else if (font == 60) {
            return "chatFont.fnt";
        } 
        else if (font == 61) {
            return "goldFont.fnt";
        }
        else {
            return "bigFont.fnt";
        }
    }

    CCTag* CCTag::create(int tag) {
        auto ret = new CCTag;

        ret->setTag(tag);

        ret->autorelease();

        return ret;
    }

    #ifdef GEODE_IS_MACOS
        #include <CoreGraphics/CoreGraphics.h>
    #endif

    bool modifierDown(KeyboardModifier modifier) {
        if (modifier & KeyboardModifier::None) {
            return false;
        }
        
        if (modifier & KeyboardModifier::Alt && !CCKeyboardDispatcher::get()->getAltKeyPressed()) {
            return false;
        }
        if (modifier & KeyboardModifier::Shift && !CCKeyboardDispatcher::get()->getShiftKeyPressed()) {
            return false;
        }
        if (
            modifier & KeyboardModifier::Control 
            #ifdef GEODE_IS_MACOS
            && !(CGEventSourceFlagsState(kCGEventSourceStateCombinedSessionState) & kCGEventFlagMaskControl)
            #else
            && CCKeyboardDispatcher::get()->getControlKeyPressed()
            #endif
        ) {
            return false;
        }
        if (modifier & KeyboardModifier::Super && !CCKeyboardDispatcher::get()->getCommandKeyPressed()) {
            return false;
        }

        return true;
    }

    bool weightedFuzzyMatch(geode::ZStringView str, geode::ZStringView query, double wight, double& out) {
        int score;

        if (fts::fuzzy_match(query.c_str(), str.c_str(), score)) {
            out = std::max(out, score * wight);
            
            return true;
        }
        
        return false;
    } 
}