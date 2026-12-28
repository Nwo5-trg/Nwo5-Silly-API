#pragma once

#include "editor.hpp"
#include "constants.hpp"

namespace nwo5::editor::trigger {
    enum class LabelType {
        None,
        Target,
        TargetCenter,
        Item,
        Collision,
        Other
    };

    enum class Category {
        Other,
        Area,
        EditArea,
        Camera,
        Shader,
        EnterEffect,
        AdvancedEnter
    };

    enum class InputType {
        Group,
        Color,
        Control,
        Animation,
        Item,
        GroupArray,
        Collision,
        Effect,
        Channel,
        EnterChannel,
        SongChannel,
        SFX,
        SFXUnique,
        Gradient,
        Mixed,
        None
    };

    enum class ObjectType {
        Normal,
        Trigger,
        Special
    };

    class Input final {
    private:
        bool m_conditional = false;
        InputType m_type = InputType::None;
        InputType m_secondaryType = InputType::None;

    public:
        constexpr Input()
            = default;
        constexpr Input(InputType type)
            : m_type(type) {}
        constexpr Input(InputType type, InputType secondaryType)
            : m_type(type), m_secondaryType(secondaryType) {}
        constexpr Input(InputType type, bool conditional)
            : m_type(type), m_conditional(conditional) {}

        InputType type() const {
            return m_type;
        }
        InputType secondaryType() const {
            return m_secondaryType;
        }
        bool exists() const {
            return m_type != InputType::None;
        }
        bool mixed() const {
            return m_secondaryType != InputType::None;
        }
        bool conditional() const {
            return m_conditional;
        }
    };

    class TriggerInfo final {
    private:
        ObjectType m_type = ObjectType::Normal;

        Input m_primaryTarget{};
        Input m_secondaryTarget{};
        Input m_primaryInput{};
        Input m_secondaryInput{};

        bool m_duration = false;
        bool m_easing = false;
        LabelType m_labelType = LabelType::None;

        cocos2d::ccColor3B m_color{};
        Category m_category = Category::Other;
    
    public:

        constexpr TriggerInfo() 
            = default;
        constexpr TriggerInfo(
            Input primaryTarget,
            Input secondaryTarget,
            Input primaryInput,
            Input secondaryInput,
            bool duration,
            bool easing,
            LabelType labelType,
            cocos2d::ccColor3B color,
            Category category,
            ObjectType type = ObjectType::Trigger
        )
            : m_type(type),
              m_primaryTarget(primaryTarget), m_secondaryTarget(secondaryTarget),
              m_primaryInput(primaryInput), m_secondaryInput(secondaryInput),
              m_duration(duration), m_easing(easing), m_labelType(labelType),
              m_color(color), m_category(category) {}

              ObjectType type() const {
            return m_type;
        }
        bool isTrigger() const {
            return m_type == ObjectType::Trigger;
        }
        bool isNormal() const {
            return m_type == ObjectType::Normal;
        }

        /// e.g. toggle trigger target, move trigger target, color trigger target, sfx trigger gid 1, *edit* sfx trigger unique id, counter label item id, gray scale shader reference color channel
        const Input& primaryTarget() const {
            return m_primaryTarget;
        }
        /// same as primary target
        const Input& target() const {
            return m_primaryTarget;
        }
        /// e.g. rotate trigger center, random trigger gid 2, collision state off, counter trigger item id, timer trigger item id, lens circle shader refernce color channel
        const Input& secondaryTarget() const {
            return m_secondaryTarget;
        }
        /// same as secondary target
        const Input& center() const {
            return m_secondaryTarget;
        }
        /// e.g. item edit item 1 move trigger target pos gid, area trigger effect id, sfx trigger unique id, *edit* sfx trigger gid 1
        const Input& primaryInput() const {
            return m_primaryInput;
        }
        /// same as primary input
        const Input& identifer() const {
            return m_primaryInput;
        }
        /// e.g. collision trigger block b, item edit item 2, tint rea trigger reference channel
        const Input& secondaryInput() const {
            return m_secondaryInput;
        }

        bool duration() const {
            return m_duration;
        }
        bool easing() const {
            return m_easing;
        }
        bool hasLabel() const {
            return m_labelType != LabelType::None;
        }
        LabelType labelType() const {
            return m_labelType;
        }

        cocos2d::ccColor3B color() const {
            return m_color;
        }
        bool categorized() const {
            return m_category != Category::Other;
        }
        Category category() const {
            return m_category;
        }
    };

    namespace impl {
        template<int ID>
        struct Trigger {
            static constexpr TriggerInfo info{};
            using Type = EffectGameObject;
        };
    }

    template<int ID>
    constexpr auto Info = impl::Trigger<ID>::info;
    template<int ID>
    using Type = impl::Trigger<ID>::TriggerType;
}

// making this collapsable
namespace nwo5::editor::trigger {
    template<> struct impl::Trigger<ObjectID::ColorTrigger> {
        static constexpr TriggerInfo info{
            InputType::Color, {InputType::Color, true}, InputType::None, InputType::None, 
            true, false, LabelType::Target,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "target is m_targetColor";
    };
    template<> struct impl::Trigger<ObjectID::MoveTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, {InputType::Group, true}, {InputType::Group, true}, InputType::None, 
            true, true, LabelType::Target,
            {255, 0, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "center gid is m_targetModCenterID, targetpos gid is center";
    };
    template<> struct impl::Trigger<ObjectID::StopTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, InputType::Control}, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::Target,
            {163, 0, 86}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::PulseTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Color, InputType::Group}, {InputType::Color, true}, InputType::None, InputType::None, 
            true, false, LabelType::Target,
            {255, 255, 0}, Category::Other
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "always uses target group regardless of mode, duration uses 3 members in EffectGameObject";
    };
    template<> struct impl::Trigger<ObjectID::AlphaTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            true, false, LabelType::Target,
            {0, 255, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ToggleTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::Target,
            {255, 63, 63}, Category::Other
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "color can change based on toggle";
    };
    template<> struct impl::Trigger<ObjectID::SpawnTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, {InputType::GroupArray, true}, InputType::None, InputType::None, 
            false, false, LabelType::Target,
            {35, 204, 127}, Category::Other
        };
        using TriggerType = SpawnTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::RotateTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, {InputType::Group, true}, InputType::None, 
            true, true, LabelType::Target,
            {127, 127, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ScaleTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::None, InputType::None, 
            true, true, LabelType::Target,
            {63, 191, 255}, Category::Other
        };
        using TriggerType = TransformTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::FollowTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::None, InputType::None, 
            true, false, LabelType::Target,
            {255, 127, 127}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ShakeTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, false, LabelType::None,
            {255, 255, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::AnimateTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Animation, InputType::None, InputType::None, 
            false, false, LabelType::Target,
            {255, 183, 0}, Category::Other
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "animation id is m_animationID";
    };
    template<> struct impl::Trigger<ObjectID::KeyframeAnimationTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::Animation, InputType::None, 
            false, false, LabelType::Target,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = KeyframeAnimTriggerObject;
        static constexpr auto note = "parent gid is center, animation group is m_animationID";
    };
    template<> struct impl::Trigger<ObjectID::FollowPlayerYTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            true, false, LabelType::Target,
            {255, 255, 127}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::AdvancedFollowTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::None, InputType::None, 
            false, false, LabelType::Target,
            {204, 255, 199}, Category::Other
        };
        using TriggerType = AdvancedFollowTriggerObject;
        static constexpr auto note = "follow gid is center";
    };
    template<> struct impl::Trigger<ObjectID::EditAdvancedFollowTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, InputType::Control}, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::Target,
            {204, 255, 199}, Category::Other
        };
        using TriggerType = AdvancedFollowTriggerObject;
    };
    template<> struct impl::Trigger<ObjectID::ReTargetAdvancedFollowTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, InputType::Control}, InputType::Group, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {204, 255, 199}, Category::Other
        };
        using TriggerType = AdvancedFollowTriggerObject;
        static constexpr auto note = "follow gid is center";
    };
    template<> struct impl::Trigger<ObjectID::AreaMoveTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::Effect, InputType::None, 
            false, true, LabelType::None,
            {255, 0, 255}, Category::Area
        };
        using TriggerType = EnterEffectObject;
        static constexpr auto note = "easing has 2 types stored in EnterEffectObject, effect id is m_effectID, when m_special target isnt 0, its prioritized over center group";
    };
    template<> struct impl::Trigger<ObjectID::AreaRotateTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::Effect, InputType::None, 
            false, true, LabelType::None,
            {127, 127, 255}, Category::Area
        };
        using TriggerType = EnterEffectObject;
        static constexpr auto note = "easing has 2 types stored in EnterEffectObject, effect id is m_effectID, when m_special target isnt 0, its prioritized over center group";
    };
    template<> struct impl::Trigger<ObjectID::AreaScaleTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::Effect, InputType::None, 
            false, true, LabelType::None,
            {63, 191, 255}, Category::Area
        };
        using TriggerType = EnterEffectObject;
        static constexpr auto note = "easing has 2 types stored in EnterEffectObject, effect id is m_effectID, when m_special target isnt 0, its prioritized over center group";
    };
    template<> struct impl::Trigger<ObjectID::AreaFadeTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::Effect, InputType::None, 
            false, true, LabelType::None,
            {0, 255, 255}, Category::Area
        };
        using TriggerType = EnterEffectObject;
        static constexpr auto note = "easing has 2 types stored in EnterEffectObject, effect id is m_effectID, when m_special target isnt 0, its prioritized over center group";
    };
    template<> struct impl::Trigger<ObjectID::AreaTintTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::Effect, InputType::Color, 
            false, true, LabelType::None,
            {255, 255, 0}, Category::Area
        };
        using TriggerType = EnterEffectObject;
        static constexpr auto note = "easing has 2 types stored in EnterEffectObject, effect id is m_effectID, color reference channel is m_tintChannelID, when m_special target isnt 0, its prioritized over center group";
    };
    template<> struct impl::Trigger<ObjectID::EditAreaMoveTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, InputType::Effect}, InputType::None, InputType::None, InputType::None, 
            false, true, LabelType::None,
            {255, 0, 255}, Category::EditArea
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::EditAreaRotateTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, InputType::Effect}, InputType::None, InputType::None, InputType::None, 
            false, true, LabelType::None,
            {127, 127, 255}, Category::EditArea
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::EditAreaScaleTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, InputType::Effect}, InputType::None, InputType::None, InputType::None, 
            false, true, LabelType::None,
            {63, 191, 255}, Category::EditArea
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::EditAreaFadeTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, InputType::Effect}, InputType::None, InputType::None, InputType::None, 
            false, true, LabelType::None,
            {0, 255, 255}, Category::EditArea
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::EditAreaTintTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, InputType::Effect}, InputType::None, InputType::None, InputType::None, 
            false, true, LabelType::None,
            {255, 255, 0}, Category::EditArea
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::AreaStopTrigger> {
        static constexpr TriggerInfo info{
            InputType::Effect, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "effect id is target";
    };
    template<> struct impl::Trigger<ObjectID::ChangeBackgroundTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = ArtTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ChangeGroundTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = ArtTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ChangeMiddlegroundTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = ArtTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::TouchTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::Target,
            {0, 136, 178}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::CountTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Item, InputType::None, InputType::None, 
            false, false, LabelType::Target,
            {255, 182, 255}, Category::Other
        };
        using TriggerType = CountTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::InstantCountTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Item, InputType::None, InputType::None, 
            false, false, LabelType::Item,
            {255, 127, 255}, Category::Other
        };
        using TriggerType = CountTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::PickupTrigger> {
        static constexpr TriggerInfo info{
            InputType::Item, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::Item,
            {255, 108, 0}, Category::Other
        };
        using TriggerType = CountTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::TimeTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Item, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = TimerTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::TimeEventTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Item, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {0, 255, 255}, Category::Other
        };
        using TriggerType = TimerTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::TimeControlTrigger> {
        static constexpr TriggerInfo info{
            InputType::Item, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 0}, Category::Other
        };
        using TriggerType = TimerTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ItemEditTrigger> {
        static constexpr TriggerInfo info{
            InputType::Item, InputType::None, InputType::Item, InputType::Item, 
            false, false, LabelType::None,
            {0, 255, 255}, Category::Other
        };
        using TriggerType = ItemTriggerGameObject;
        static constexpr auto note = "target item id is target";
    };
    template<> struct impl::Trigger<ObjectID::ItemCompareTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::Item, InputType::Item, 
            false, false, LabelType::None,
            {255, 255, 0}, Category::Other
        };
        using TriggerType = ItemTriggerGameObject;
        static constexpr auto note = "true gid is target, false gid is center";
    };
    template<> struct impl::Trigger<ObjectID::PersistentItemSetupTrigger> {
        static constexpr TriggerInfo info{
            InputType::Item, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::RandomTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::None, InputType::None, 
            false, false, LabelType::TargetCenter,
            {63, 127, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "chance is m_duration (\?\?\?)";
    };
    template<> struct impl::Trigger<ObjectID::AdvancedRandomTrigger> {
        static constexpr TriggerInfo info{
            InputType::GroupArray, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {165, 93, 255}, Category::Other
        };
        using TriggerType = RandTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::SequenceTrigger> {
        static constexpr TriggerInfo info{
            InputType::GroupArray, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {165, 93, 255}, Category::Other
        };
        using TriggerType = SequenceTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::SpawnParticleTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {149, 149, 149}, Category::Other
        };
        using TriggerType = SpawnParticleGameObject;
        static constexpr auto note = "particle group is target, position group is center";
    };
    template<> struct impl::Trigger<ObjectID::ResetTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 100, 0}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ZoomCameraTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {127, 127, 255}, Category::Camera
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::StaticCameraTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 127, 127}, Category::Camera
        };
        using TriggerType = CameraTriggerGameObject;
        static constexpr auto note = "target id is center (\?\?\?)";
    };
    template<> struct impl::Trigger<ObjectID::OffsetCameraTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Camera // todo color
        };
        using TriggerType = CameraTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::GameplayOffsetCameraTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Camera // todo color
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::RotateCameraTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 0}, Category::Camera
        };
        using TriggerType = CameraTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::EdgeCameraTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {63, 191, 255}, Category::Camera
        };
        using TriggerType = CameraTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ModeCameraTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Camera // todo color
        };
        using TriggerType = CameraTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ReverseTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::GameplayRotationTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Channel, true}, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = RotateGameplayGameObject;
    };
    template<> struct impl::Trigger<ObjectID::SongTrigger> {
        static constexpr TriggerInfo info{
            InputType::SongChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = SongTriggerGameObject;
    };
    template<> struct impl::Trigger<ObjectID::EditSongTrigger> {
        static constexpr TriggerInfo info{
            InputType::SongChannel, InputType::None, InputType::Group, InputType::Group, 
            true, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = SongTriggerGameObject;
        static constexpr auto note = "gid 1 is target, gid 2 is center";
    };
    template<> struct impl::Trigger<ObjectID::SFXTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::SFXUnique, InputType::SFX, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other
        };
        using TriggerType = SFXTriggerGameObject;
        static constexpr auto note = "gid 1 is target, gid 2 is center, unique id and sfxgroup are in SFXTriggerGameObject";
    };
    template<> struct impl::Trigger<ObjectID::EditSFXTrigger> {
        static constexpr TriggerInfo info{
            InputType::SFXUnique, InputType::SFX, InputType::Group, InputType::Group, 
            true, false, LabelType::None,
            {255, 255, 255}, Category::Other
        };
        using TriggerType = SFXTriggerGameObject;
        static constexpr auto note = "gid 1 is target, gid 2 is center, unique id, group id, and sfxgroup are in SFXTriggerGameObject";
    };
    template<> struct impl::Trigger<ObjectID::EventTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other
        };
        using TriggerType = EventLinkTrigger;
    };
    template<> struct impl::Trigger<ObjectID::TimeWarpTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, false, LabelType::None,
            {153, 128, 153}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::EditMiddlegroundTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 128, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::BackgroundSpeedTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {128, 255, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::MiddlegroundSpeedTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 128, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::CounterLabel> {
        static constexpr TriggerInfo info{
            InputType::Item, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::Item,
            {255, 255, 255}, Category::Other,
            ObjectType::Special
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::UITrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other
        };
        using TriggerType = UISettingsGameObject;
        static constexpr auto note = "gid is target, ui target is center";
    };
    template<> struct impl::Trigger<ObjectID::LinkVisibleTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::CollisionTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::Collision, InputType::Collision, 
            false, false, LabelType::Target,
            {83, 66, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "block a is itemid, lock b is itemid2";
    };
    template<> struct impl::Trigger<ObjectID::InstantCollisionTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::Collision, InputType::Collision, 
            false, false, LabelType::Target,
            {83, 191, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "block a is itemid, lock b is itemid2, true gid is target, false gid is center";
    };
    template<> struct impl::Trigger<ObjectID::CollisionStateBlock> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::None, InputType::None, 
            false, false, LabelType::TargetCenter,
            {255, 255, 255}, Category::Other,
            ObjectType::Special
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::CollisionBlock> {
        static constexpr TriggerInfo info{
            InputType::Collision, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::Collision,
            {255, 255, 255}, Category::Other,
            ObjectType::Special
        };
        using TriggerType = EffectGameObject;
        static constexpr auto note = "block id is itemid";
    };
    template<> struct impl::Trigger<ObjectID::PlayerTouchToggleBlock> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other,
            ObjectType::Special
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::OnDeathTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::Target,
            {204, 101, 101}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::DisableGhostTrail> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::EnableGhostTrail> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ShowPlayerTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::HidePlayerTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::BackgroundEffectOnTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::BackgroundEffectOffTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::EndTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Group, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {0, 0, 0}, Category::Other
        };
        using TriggerType = EndTriggerGameObject;
        static constexpr auto note = "spawn id is target, target pos is center";
    };
    template<> struct impl::Trigger<ObjectID::PlayerControlTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {101, 255, 255}, Category::Other
        };
        using TriggerType = PlayerControlGameObject;
    };
    template<> struct impl::Trigger<ObjectID::OptionsTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = GameOptionsTrigger;
    };
    template<> struct impl::Trigger<ObjectID::GradientTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::Gradient, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = GradientTriggerObject;
    };
    template<> struct impl::Trigger<ObjectID::GravityTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {0, 255, 255}, Category::Other
        };
        using TriggerType = EffectGameObject;
    };
    template<> struct impl::Trigger<ObjectID::TeleportTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {104, 226, 255}, Category::Other
        };
        using TriggerType = TeleportPortalObject;
    };
    template<> struct impl::Trigger<ObjectID::ShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = ShaderGameObject;
    };
    template<> struct impl::Trigger<ObjectID::ShockWaveShaderTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, true}, InputType::None, InputType::None, InputType::None, 
            true, false, LabelType::None,
            {128, 128, 128}, Category::Shader
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "center id (which btw appears when u click target) is target, fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::ShockLineShaderTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, true}, InputType::None, InputType::None, InputType::None, 
            true, false, LabelType::None,
            {128, 128, 128}, Category::Shader
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "center id (which btw appears when u click target) is target, fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::GlitchShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, false, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::ChromaticAberrationShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::ChromaticGlitchShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::PixelateShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::LensCircleShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Color, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {128, 128, 128}, Category::Shader
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "center id is target, fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::RadialBlurShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Color, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "center id (which btw appears when u click target) is target, fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::MotionBlurShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::Group, InputType::Color, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {128, 128, 128}, Category::Shader
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::BulgeShaderTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, true}, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {128, 128, 128}, Category::Shader
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "center id (which btw appears when u click target) is target, fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::PinchShaderTrigger> {
        static constexpr TriggerInfo info{
            {InputType::Group, true}, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "center id (which btw appears when u click target) is target, fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::GrayscaleShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::Color, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::SepiaShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::InvertColorTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::HueShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::EditColorShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::SplitScreenShaderTrigger> {
        static constexpr TriggerInfo info{
            InputType::None, InputType::None, InputType::None, InputType::None, 
            true, true, LabelType::None,
            {255, 255, 255}, Category::Shader // todo color
        };
        using TriggerType = ShaderGameObject;
        static constexpr auto note = "fadetime is ShaderGameObject fade in";
    };
    template<> struct impl::Trigger<ObjectID::NoEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::FadeTopEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::FadeBottomEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::FadeLeftEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::FadeRightEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::SmallToBigEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::BigToSmallEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::ChaoticEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::HalveLeftEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::HalveRightEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::HalveEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::InverseHalveEnterEffect> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::NoEnterEffectTrigger> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::EnterEffect // todo color
        };
        using TriggerType = EnterEffectObject;
    };  
    template<> struct impl::Trigger<ObjectID::EnterMoveTrigger> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::Effect, InputType::None, 
            false, true, LabelType::None,
            {255, 255, 255}, Category::AdvancedEnter // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::EnterRotateTrigger> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::Effect, InputType::None, 
            false, true, LabelType::None,
            {255, 255, 255}, Category::AdvancedEnter // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::EnterScaleTrigger> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::Effect, InputType::None, 
            false, true, LabelType::None,
            {255, 255, 255}, Category::AdvancedEnter // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::EnterFadeTrigger> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::Effect, InputType::None, 
            false, true, LabelType::None,
            {255, 255, 255}, Category::AdvancedEnter // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::EnterTintTrigger> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::None, InputType::Effect, InputType::None, 
            false, true, LabelType::None,
            {255, 255, 255}, Category::AdvancedEnter // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::EnterStopTrigger> {
        static constexpr TriggerInfo info{
            InputType::EnterChannel, InputType::Effect, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other // todo color
        };
        using TriggerType = EnterEffectObject;
    };
    template<> struct impl::Trigger<ObjectID::PercentTrigger> {
        static constexpr TriggerInfo info{
            InputType::Item, InputType::None, InputType::None, InputType::None, 
            false, false, LabelType::None,
            {255, 255, 255}, Category::Other
        };
        using TriggerType = EnterEffectObject;
    };
}

namespace nwo5::editor::trigger {
    namespace impl {
        constexpr auto createTriggerInfoArray() {
            std::array<TriggerInfo, nwo5::editor::constants::MAX_OBJECT_ID + 1> arr;

            arr[ObjectID::ColorTrigger] = Info<ObjectID::ColorTrigger>;
            arr[ObjectID::MoveTrigger] = Info<ObjectID::MoveTrigger>;
            arr[ObjectID::StopTrigger] = Info<ObjectID::StopTrigger>;
            arr[ObjectID::PulseTrigger] = Info<ObjectID::PulseTrigger>;
            arr[ObjectID::AlphaTrigger] = Info<ObjectID::AlphaTrigger>;
            arr[ObjectID::ToggleTrigger] = Info<ObjectID::ToggleTrigger>;
            arr[ObjectID::SpawnTrigger] = Info<ObjectID::SpawnTrigger>;
            arr[ObjectID::RotateTrigger] = Info<ObjectID::RotateTrigger>;
            arr[ObjectID::ScaleTrigger] = Info<ObjectID::ScaleTrigger>;
            arr[ObjectID::FollowTrigger] = Info<ObjectID::FollowTrigger>;
            arr[ObjectID::ShakeTrigger] = Info<ObjectID::ShakeTrigger>;
            arr[ObjectID::AnimateTrigger] = Info<ObjectID::AnimateTrigger>;
            arr[ObjectID::KeyframeAnimationTrigger] = Info<ObjectID::KeyframeAnimationTrigger>;
            arr[ObjectID::FollowPlayerYTrigger] = Info<ObjectID::FollowPlayerYTrigger>;
            arr[ObjectID::AdvancedFollowTrigger] = Info<ObjectID::AdvancedFollowTrigger>;
            arr[ObjectID::EditAdvancedFollowTrigger] = Info<ObjectID::EditAdvancedFollowTrigger>;
            arr[ObjectID::ReTargetAdvancedFollowTrigger] = Info<ObjectID::ReTargetAdvancedFollowTrigger>;
            arr[ObjectID::AreaMoveTrigger] = Info<ObjectID::AreaMoveTrigger>;
            arr[ObjectID::AreaRotateTrigger] = Info<ObjectID::AreaRotateTrigger>;
            arr[ObjectID::AreaScaleTrigger] = Info<ObjectID::AreaScaleTrigger>;
            arr[ObjectID::AreaFadeTrigger] = Info<ObjectID::AreaFadeTrigger>;
            arr[ObjectID::AreaTintTrigger] = Info<ObjectID::AreaTintTrigger>;
            arr[ObjectID::EditAreaMoveTrigger] = Info<ObjectID::EditAreaMoveTrigger>;
            arr[ObjectID::EditAreaRotateTrigger] = Info<ObjectID::EditAreaRotateTrigger>;
            arr[ObjectID::EditAreaScaleTrigger] = Info<ObjectID::EditAreaScaleTrigger>;
            arr[ObjectID::EditAreaFadeTrigger] = Info<ObjectID::EditAreaFadeTrigger>;
            arr[ObjectID::EditAreaTintTrigger] = Info<ObjectID::EditAreaTintTrigger>;
            arr[ObjectID::AreaStopTrigger] = Info<ObjectID::AreaStopTrigger>;
            arr[ObjectID::ChangeBackgroundTrigger] = Info<ObjectID::ChangeBackgroundTrigger>;
            arr[ObjectID::ChangeGroundTrigger] = Info<ObjectID::ChangeGroundTrigger>;
            arr[ObjectID::ChangeMiddlegroundTrigger] = Info<ObjectID::ChangeMiddlegroundTrigger>;
            arr[ObjectID::TouchTrigger] = Info<ObjectID::TouchTrigger>;
            arr[ObjectID::CountTrigger] = Info<ObjectID::CountTrigger>;
            arr[ObjectID::InstantCountTrigger] = Info<ObjectID::InstantCountTrigger>;
            arr[ObjectID::PickupTrigger] = Info<ObjectID::PickupTrigger>;
            arr[ObjectID::TimeTrigger] = Info<ObjectID::TimeTrigger>;
            arr[ObjectID::TimeEventTrigger] = Info<ObjectID::TimeEventTrigger>;
            arr[ObjectID::TimeControlTrigger] = Info<ObjectID::TimeControlTrigger>;
            arr[ObjectID::ItemEditTrigger] = Info<ObjectID::ItemEditTrigger>;
            arr[ObjectID::ItemCompareTrigger] = Info<ObjectID::ItemCompareTrigger>;
            arr[ObjectID::PersistentItemSetupTrigger] = Info<ObjectID::PersistentItemSetupTrigger>;
            arr[ObjectID::RandomTrigger] = Info<ObjectID::RandomTrigger>;
            arr[ObjectID::AdvancedRandomTrigger] = Info<ObjectID::AdvancedRandomTrigger>;
            arr[ObjectID::SequenceTrigger] = Info<ObjectID::SequenceTrigger>;
            arr[ObjectID::SpawnParticleTrigger] = Info<ObjectID::SpawnParticleTrigger>;
            arr[ObjectID::ResetTrigger] = Info<ObjectID::ResetTrigger>;
            arr[ObjectID::ZoomCameraTrigger] = Info<ObjectID::ZoomCameraTrigger>;
            arr[ObjectID::StaticCameraTrigger] = Info<ObjectID::StaticCameraTrigger>;
            arr[ObjectID::OffsetCameraTrigger] = Info<ObjectID::OffsetCameraTrigger>;
            arr[ObjectID::GameplayOffsetCameraTrigger] = Info<ObjectID::GameplayOffsetCameraTrigger>;
            arr[ObjectID::RotateCameraTrigger] = Info<ObjectID::RotateCameraTrigger>;
            arr[ObjectID::EdgeCameraTrigger] = Info<ObjectID::EdgeCameraTrigger>;
            arr[ObjectID::ModeCameraTrigger] = Info<ObjectID::ModeCameraTrigger>;
            arr[ObjectID::ReverseTrigger] = Info<ObjectID::ReverseTrigger>;
            arr[ObjectID::GameplayRotationTrigger] = Info<ObjectID::GameplayRotationTrigger>;
            arr[ObjectID::SongTrigger] = Info<ObjectID::SongTrigger>;
            arr[ObjectID::EditSongTrigger] = Info<ObjectID::EditSongTrigger>;
            arr[ObjectID::SFXTrigger] = Info<ObjectID::SFXTrigger>;
            arr[ObjectID::EditSFXTrigger] = Info<ObjectID::EditSFXTrigger>;
            arr[ObjectID::EventTrigger] = Info<ObjectID::EventTrigger>;
            arr[ObjectID::TimeWarpTrigger] = Info<ObjectID::TimeWarpTrigger>;
            arr[ObjectID::EditMiddlegroundTrigger] = Info<ObjectID::EditMiddlegroundTrigger>;
            arr[ObjectID::BackgroundSpeedTrigger] = Info<ObjectID::BackgroundSpeedTrigger>;
            arr[ObjectID::MiddlegroundSpeedTrigger] = Info<ObjectID::MiddlegroundSpeedTrigger>;
            arr[ObjectID::CounterLabel] = Info<ObjectID::CounterLabel>;
            arr[ObjectID::UITrigger] = Info<ObjectID::UITrigger>;
            arr[ObjectID::LinkVisibleTrigger] = Info<ObjectID::LinkVisibleTrigger>;
            arr[ObjectID::CollisionTrigger] = Info<ObjectID::CollisionTrigger>;
            arr[ObjectID::InstantCollisionTrigger] = Info<ObjectID::InstantCollisionTrigger>;
            arr[ObjectID::CollisionStateBlock] = Info<ObjectID::CollisionStateBlock>;
            arr[ObjectID::CollisionBlock] = Info<ObjectID::CollisionBlock>;
            arr[ObjectID::PlayerTouchToggleBlock] = Info<ObjectID::PlayerTouchToggleBlock>;
            arr[ObjectID::OnDeathTrigger] = Info<ObjectID::OnDeathTrigger>;
            arr[ObjectID::DisableGhostTrail] = Info<ObjectID::DisableGhostTrail>;
            arr[ObjectID::EnableGhostTrail] = Info<ObjectID::EnableGhostTrail>;
            arr[ObjectID::ShowPlayerTrigger] = Info<ObjectID::ShowPlayerTrigger>;
            arr[ObjectID::HidePlayerTrigger] = Info<ObjectID::HidePlayerTrigger>;
            arr[ObjectID::BackgroundEffectOnTrigger] = Info<ObjectID::BackgroundEffectOnTrigger>;
            arr[ObjectID::BackgroundEffectOffTrigger] = Info<ObjectID::BackgroundEffectOffTrigger>;
            arr[ObjectID::EndTrigger] = Info<ObjectID::EndTrigger>;
            arr[ObjectID::PlayerControlTrigger] = Info<ObjectID::PlayerControlTrigger>;
            arr[ObjectID::OptionsTrigger] = Info<ObjectID::OptionsTrigger>;
            arr[ObjectID::GradientTrigger] = Info<ObjectID::GradientTrigger>;
            arr[ObjectID::GravityTrigger] = Info<ObjectID::GravityTrigger>;
            arr[ObjectID::TeleportTrigger] = Info<ObjectID::TeleportTrigger>;
            arr[ObjectID::ShaderTrigger] = Info<ObjectID::ShaderTrigger>;
            arr[ObjectID::ShockWaveShaderTrigger] = Info<ObjectID::ShockWaveShaderTrigger>;
            arr[ObjectID::ShockLineShaderTrigger] = Info<ObjectID::ShockLineShaderTrigger>;
            arr[ObjectID::GlitchShaderTrigger] = Info<ObjectID::GlitchShaderTrigger>;
            arr[ObjectID::ChromaticAberrationShaderTrigger] = Info<ObjectID::ChromaticAberrationShaderTrigger>;
            arr[ObjectID::ChromaticGlitchShaderTrigger] = Info<ObjectID::ChromaticGlitchShaderTrigger>;
            arr[ObjectID::PixelateShaderTrigger] = Info<ObjectID::PixelateShaderTrigger>;
            arr[ObjectID::LensCircleShaderTrigger] = Info<ObjectID::LensCircleShaderTrigger>;
            arr[ObjectID::RadialBlurShaderTrigger] = Info<ObjectID::RadialBlurShaderTrigger>;
            arr[ObjectID::MotionBlurShaderTrigger] = Info<ObjectID::MotionBlurShaderTrigger>;
            arr[ObjectID::BulgeShaderTrigger] = Info<ObjectID::BulgeShaderTrigger>;
            arr[ObjectID::PinchShaderTrigger] = Info<ObjectID::PinchShaderTrigger>;
            arr[ObjectID::GrayscaleShaderTrigger] = Info<ObjectID::GrayscaleShaderTrigger>;
            arr[ObjectID::SepiaShaderTrigger] = Info<ObjectID::SepiaShaderTrigger>;
            arr[ObjectID::InvertColorTrigger] = Info<ObjectID::InvertColorTrigger>;
            arr[ObjectID::HueShaderTrigger] = Info<ObjectID::HueShaderTrigger>;
            arr[ObjectID::EditColorShaderTrigger] = Info<ObjectID::EditColorShaderTrigger>;
            arr[ObjectID::SplitScreenShaderTrigger] = Info<ObjectID::SplitScreenShaderTrigger>;
            arr[ObjectID::NoEnterEffect] = Info<ObjectID::NoEnterEffect>;
            arr[ObjectID::FadeTopEnterEffect] = Info<ObjectID::FadeTopEnterEffect>;
            arr[ObjectID::FadeBottomEnterEffect] = Info<ObjectID::FadeBottomEnterEffect>;
            arr[ObjectID::FadeLeftEnterEffect] = Info<ObjectID::FadeLeftEnterEffect>;
            arr[ObjectID::FadeRightEnterEffect] = Info<ObjectID::FadeRightEnterEffect>;
            arr[ObjectID::SmallToBigEnterEffect] = Info<ObjectID::SmallToBigEnterEffect>;
            arr[ObjectID::BigToSmallEnterEffect] = Info<ObjectID::BigToSmallEnterEffect>;
            arr[ObjectID::ChaoticEnterEffect] = Info<ObjectID::ChaoticEnterEffect>;
            arr[ObjectID::HalveLeftEnterEffect] = Info<ObjectID::HalveLeftEnterEffect>;
            arr[ObjectID::HalveRightEnterEffect] = Info<ObjectID::HalveRightEnterEffect>;
            arr[ObjectID::HalveEnterEffect] = Info<ObjectID::HalveEnterEffect>;
            arr[ObjectID::InverseHalveEnterEffect] = Info<ObjectID::InverseHalveEnterEffect>;
            arr[ObjectID::NoEnterEffectTrigger] = Info<ObjectID::NoEnterEffectTrigger>;
            arr[ObjectID::EnterMoveTrigger] = Info<ObjectID::EnterMoveTrigger>;
            arr[ObjectID::EnterRotateTrigger] = Info<ObjectID::EnterRotateTrigger>;
            arr[ObjectID::EnterScaleTrigger] = Info<ObjectID::EnterScaleTrigger>;
            arr[ObjectID::EnterFadeTrigger] = Info<ObjectID::EnterFadeTrigger>;
            arr[ObjectID::EnterTintTrigger] = Info<ObjectID::EnterTintTrigger>;
            arr[ObjectID::EnterStopTrigger] = Info<ObjectID::EnterStopTrigger>;
            arr[ObjectID::PercentTrigger] = Info<ObjectID::PercentTrigger>;

            return arr;
        }
    }

    /// check if object is trigger
    /// @returns if object is trigger
    SILLY_API_DLL bool is(int id);
    /// check if object is trigger
    /// @returns if object is trigger
    SILLY_API_DLL bool is(GameObject* obj);
    SILLY_API_DLL ObjectType type(int id);
    SILLY_API_DLL ObjectType type(GameObject* obj);

    /// get trigger info for object
    SILLY_API_DLL const TriggerInfo& get(int id);
    /// get trigger info for object
    SILLY_API_DLL const TriggerInfo& get(GameObject* obj);

    /// value of primary target
    SILLY_API_DLL int primaryTarget(GameObject* obj);
    /// runtime type of primary target e.g. type for pulse trigger would change when use group id is selected
    SILLY_API_DLL InputType primaryTargetType(GameObject* obj);
    SILLY_API_DLL void setPrimaryTarget(GameObject* obj, int val);
    /// same as primary target
    SILLY_API_DLL int target(GameObject* obj);
    /// same as primary target
    SILLY_API_DLL InputType targetType(GameObject* obj);
    /// same as primary target
    SILLY_API_DLL void setTarget(GameObject* obj, int val);

    /// value of secondary target
    SILLY_API_DLL int secondaryTarget(GameObject* obj);
    /// runtime type of secondary target
    SILLY_API_DLL InputType secondaryTargetType(GameObject* obj);
    SILLY_API_DLL void setSecondaryTarget(GameObject* obj, int val);
    /// same as secondary target
    SILLY_API_DLL int center(GameObject* obj);
    /// same as secondary target
    SILLY_API_DLL InputType centerType(GameObject* obj);
    /// same as secondary target
    SILLY_API_DLL void setCenter(GameObject* obj, int val);

    /// value of primary input
    SILLY_API_DLL int primaryInput(GameObject* obj);
    /// runtime type of primary input
    SILLY_API_DLL InputType primaryInputType(GameObject* obj);
    SILLY_API_DLL void setPrimaryInput(GameObject* obj, int val);
    /// same as primary input
    SILLY_API_DLL int identifier(GameObject* obj);
    /// same as primary input
    SILLY_API_DLL InputType identifierType(GameObject* obj);
    /// same as primary input
    SILLY_API_DLL void setIdentifier(GameObject* obj, int val);

    /// value of secondary input
    SILLY_API_DLL int secondaryInput(GameObject* obj);
    /// runtime type of secondary input
    SILLY_API_DLL InputType secondaryInputType(GameObject* obj);
    SILLY_API_DLL void setSecondaryInput(GameObject* obj, int val);

    SILLY_API_DLL bool hasDuration(int id);
    SILLY_API_DLL bool hasDuration(GameObject* obj);
    SILLY_API_DLL float duration(GameObject* obj);
    SILLY_API_DLL void setDuration(GameObject* obj, float duration);
    SILLY_API_DLL bool hasEasing(int id);
    SILLY_API_DLL bool hasEasing(GameObject* obj);
    SILLY_API_DLL EasingType easing(GameObject* obj);
    SILLY_API_DLL void setEasing(GameObject* obj, EasingType easing);

    SILLY_API_DLL bool hasLabel(int id);
    SILLY_API_DLL bool hasLabel(GameObject* obj);
    SILLY_API_DLL LabelType labelType(int id);
    SILLY_API_DLL LabelType labelType(GameObject* obj);

    SILLY_API_DLL Category category(int id);
    SILLY_API_DLL Category category(GameObject* obj);

    /// color of trigger sprite
    /// @returns trigger color (unfinished)
    SILLY_API_DLL cocos2d::ccColor3B spriteColor(int id);
    /// color of trigger sprite
    /// @returns trigger color (unfinished)
    SILLY_API_DLL cocos2d::ccColor3B spriteColor(GameObject* obj);

    /// check if activate group enabled, e.g. toggle 
    /// @note touch trigger always reutrns false
    /// @returns false if trigger doesnt support option, activate group enabled otherwise
    SILLY_API_DLL bool activateGroup(GameObject* obj);
    /// check if target mode enabled
    /// - target option in some shaders
    /// - follow object in static camera trigger
    /// - target/direction mode in move trigger
    /// - aim/follow mode in rotation trigger
    /// @returns false if trigger doesnt support option, target mode enabled otherwise
    SILLY_API_DLL bool targetModeEnabled(GameObject* obj);
}