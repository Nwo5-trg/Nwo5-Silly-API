#pragma once

#include "trigger.hpp"

namespace nwo5::editor::object {
    /// check if an object is a specific type a bit faster than a typeinfo cast
    /// @note offers the most performance increase for triggers since almost all of them are specialized here
    /// @returns a casted ptr to the obj or nullptr (should just be treated like a bool)
    template<typename ImplT, typename T = std::remove_pointer_t<ImplT>>
    requires std::derived_from<T, GameObject>
    T* is(GameObject* obj) {
        if constexpr (std::same_as<T, GameObject>) {
            return obj;
        }

        if constexpr (std::same_as<T, EffectGameObject>) {
            if (trigger::type(obj) != trigger::ObjectType::Normal || obj->m_classType == GameObjectClassType::Effect) {
                return static_cast<T*>(obj);
            }
        }
        else if constexpr (std::same_as<T, EnhancedGameObject>) {
            if (obj->m_classType == GameObjectClassType::Enhanced) {
                return static_cast<T*>(obj);
            }
        }
        else if constexpr(std::same_as<T, EnterEffectObject>) {
            const auto category = trigger::category(obj);

            if (category == trigger::Category::Area || category == trigger::Category::EditArea || category == trigger::Category::EnterEffect || category == trigger::Category::AdvancedEnter) {
                return static_cast<T*>(obj);
            }

            return nullptr;
        }
        else if constexpr(std::same_as<T, ShaderGameObject>) {
            return trigger::category(obj) == trigger::Category::Shader ?  static_cast<T*>(obj) : nullptr;
        }
        else if constexpr(std::same_as<T, CameraTriggerGameObject>) {
            return trigger::category(obj) == trigger::Category::Camera && obj->m_objectID != ObjectID::ZoomCameraTrigger && obj->m_objectID != ObjectID::GameplayOffsetCameraTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, ArtTriggerGameObject>) {
            const auto id = obj->m_objectID;
            return (id == ObjectID::ChangeBackgroundTrigger || id == ObjectID::ChangeGroundTrigger || id == ObjectID::ChangeMiddlegroundTrigger) ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, CountTriggerGameObject>) {
            const auto id = obj->m_objectID;
            return (id == ObjectID::CountTrigger || id == ObjectID::InstantCountTrigger || id == ObjectID::PickupTrigger) ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, TimerTriggerGameObject>) {
            const auto id = obj->m_objectID;
            return (id == ObjectID::TimeTrigger || id == ObjectID::TimeEventTrigger || id == ObjectID::TimeControlTrigger) ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, ItemTriggerGameObject>) {
            const auto id = obj->m_objectID;
            return (id == ObjectID::ItemEditTrigger || id == ObjectID::ItemCompareTrigger) ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, SongTriggerGameObject>) {
            const auto id = obj->m_objectID;
            return (id == ObjectID::SongTrigger || id == ObjectID::EditSongTrigger) ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, SFXTriggerGameObject>) {
            const auto id = obj->m_objectID;
            return (id == ObjectID::SFXTrigger || id == ObjectID::EditSFXTrigger) ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, KeyframeAnimTriggerObject>) {
            return obj->m_objectID == ObjectID::KeyframeAnimationTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, SpawnTriggerGameObject>) {
            return obj->m_objectID == ObjectID::SpawnTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, TransformTriggerGameObject>) {
            return obj->m_objectID == ObjectID::ScaleTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, RandTriggerGameObject>) {
            return obj->m_objectID == ObjectID::AdvancedRandomTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, SequenceTriggerGameObject>) {
            return obj->m_objectID == ObjectID::SequenceTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, SpawnParticleGameObject>) {
            return obj->m_objectID == ObjectID::SpawnParticleTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, RotateGameplayGameObject>) {
            return obj->m_objectID == ObjectID::GameplayRotationTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, EventLinkTrigger>) {
            return obj->m_objectID == ObjectID::EventTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, UISettingsGameObject>) {
            return obj->m_objectID == ObjectID::UITrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, EndTriggerGameObject>) {
            return obj->m_objectID == ObjectID::EndTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, PlayerControlGameObject>) {
            return obj->m_objectID == ObjectID::PlayerControlTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, GameOptionsTrigger>) {
            return obj->m_objectID == ObjectID::OptionsTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, GradientTriggerObject>) {
            return obj->m_objectID == ObjectID::GradientTrigger ? static_cast<T*>(obj) : nullptr;
        }
        else if constexpr (std::same_as<T, TeleportPortalObject>) {
            return obj->m_objectID == ObjectID::TeleportTrigger ? static_cast<T*>(obj) : nullptr;
        }
        
        return geode::cast::typeinfo_cast<T*>(obj);
    }

    template<typename ImplT, typename T = std::remove_pointer_t<ImplT>>
    requires std::derived_from<T, GameObject>
    cocos2d::CCArray* filter(cocos2d::CCArray* objs) {
        auto out = cocos2d::CCArray::createWithCapacity(objs->count());

        for (auto obj : geode::cocos::CCArrayExt<GameObject*>(out)) {
            if (is<T>(obj)) {
                out->addObject(obj);
            }
        }

        return out;
    }
}