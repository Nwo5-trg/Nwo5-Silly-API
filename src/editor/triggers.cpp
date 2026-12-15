#include <editor/include.hpp>

using namespace geode::prelude;

namespace nwo5::editor::trigger {
    bool is(int id) {
        return get(id).isTrigger();
    }
    bool is(GameObject* obj) {
        return get(obj).isTrigger();
    }
    ObjectType type(int id) {
        return get(id).type();
    }
    ObjectType type(GameObject* obj) {
        return get(obj).type();
    }

    const TriggerInfo& get(int id) {
        static const auto arr = impl::createTriggerInfoArray();
        
        if (id < ObjectID::ColorTrigger || id > constants::MAX_OBJECT_ID) {
            return arr.front();
        }

        return arr[id];
    }
    const TriggerInfo& get(GameObject* obj) {
        return get(obj->m_objectID);
    }

    int primaryTarget(GameObject* obj) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);
        
        if (!info.primaryTarget().exists()) {
            return 0;
        }

        if (info.category() == Category::EnterEffect || info.category() == Category::AdvancedEnter || id == ObjectID::EnterStopTrigger) {
            return static_cast<EnterEffectObject*>(obj)->m_enterChannel;
        }

        switch (id) {
            case ObjectID::ColorTrigger: return obj->m_targetColor;
            case ObjectID::PickupTrigger: [[__fallthrough__]]; // fuck you compile with clang specifically cuz i think this looks a lil cooler :3
            case ObjectID::TimeControlTrigger: [[__fallthrough__]];
            case ObjectID::PersistentItemSetupTrigger: [[__fallthrough__]];
            case ObjectID::PercentTrigger: [[__fallthrough__]];
            case ObjectID::CounterLabel: [[__fallthrough__]];
            case ObjectID::CollisionBlock: [[__fallthrough__]];
            case ObjectID::CollisionTrigger: return static_cast<EffectGameObject*>(obj)->m_itemID;
            case ObjectID::StaticCameraTrigger: return static_cast<EffectGameObject*>(obj)->m_centerGroupID;
            case ObjectID::GameplayRotationTrigger: return static_cast<RotateGameplayGameObject*>(obj)->m_targetChannelID;
            case ObjectID::EditSongTrigger: [[__fallthrough__]];
            case ObjectID::SongTrigger: return static_cast<SongTriggerGameObject*>(obj)->m_songChannel;
            case ObjectID::EditSFXTrigger: return static_cast<SFXTriggerGameObject*>(obj)->m_sfxUniqueID;
            default: return static_cast<EffectGameObject*>(obj)->m_targetGroupID;
        }
    }
    InputType primaryTargetType(GameObject* obj) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);

        if (!info.primaryTarget().exists()) {
            return InputType::None;
        }
        
        if (!info.primaryTarget().mixed() && !info.primaryTarget().conditional()) {
            return info.primaryTarget().type();
        }

        if (info.category() == Category::EditArea) {
            return static_cast<EnterEffectObject*>(obj)->m_useEffectID ? InputType::Effect : InputType::Group;
        }

        switch (id) {
            case ObjectID::EditAdvancedFollowTrigger: [[__fallthrough__]];
            case ObjectID::ReTargetAdvancedFollowTrigger: [[__fallthrough__]];
            case ObjectID::StopTrigger: return static_cast<EffectGameObject*>(obj)->m_targetControlID ? InputType::Control : InputType::Group;
            case ObjectID::PulseTrigger: return static_cast<EffectGameObject*>(obj)->m_pulseTargetType == 1 ? InputType::Group : InputType::Color;
            case ObjectID::GameplayRotationTrigger: return static_cast<RotateGameplayGameObject*>(obj)->m_changeChannel ? InputType::Channel : InputType::None;
            case ObjectID::ShockWaveShaderTrigger: [[__fallthrough__]];
            case ObjectID::ShockLineShaderTrigger: [[__fallthrough__]];
            case ObjectID::RadialBlurShaderTrigger: [[__fallthrough__]];
            case ObjectID::BulgeShaderTrigger: return targetModeEnabled(obj) ? InputType::Group : InputType::None;
            default: return InputType::None;
        }

    }
    void setPrimaryTarget(GameObject* obj, int val) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);
        
        if (!info.primaryTarget().exists() ||info.primaryTarget().type() == InputType::GroupArray) {
            return;
        }

        if (info.category() == Category::EnterEffect || info.category() == Category::AdvancedEnter || id == ObjectID::EnterStopTrigger) {
            static_cast<EnterEffectObject*>(obj)->m_enterChannel = val;

            return;
        }

        switch (id) {
            case ObjectID::ColorTrigger: {
                obj->m_targetColor = val;
            break; }
            case ObjectID::PickupTrigger: [[__fallthrough__]];
            case ObjectID::TimeControlTrigger: [[__fallthrough__]];
            case ObjectID::PersistentItemSetupTrigger: [[__fallthrough__]];
            case ObjectID::PercentTrigger: [[__fallthrough__]];
            case ObjectID::CounterLabel: [[__fallthrough__]];
            case ObjectID::CollisionBlock: [[__fallthrough__]];
            case ObjectID::CollisionTrigger: {
                static_cast<EffectGameObject*>(obj)->m_itemID = val;
            break; }
            case ObjectID::StaticCameraTrigger: {
                static_cast<EffectGameObject*>(obj)->m_centerGroupID = val;
            break; }
            case ObjectID::GameplayRotationTrigger: {
                static_cast<RotateGameplayGameObject*>(obj)->m_targetChannelID = val;
            break; }
            case ObjectID::EditSongTrigger: [[__fallthrough__]];
            case ObjectID::SongTrigger: {
                static_cast<SongTriggerGameObject*>(obj)->m_songChannel = val;
            break; }
            case ObjectID::EditSFXTrigger: {
                static_cast<SFXTriggerGameObject*>(obj)->m_sfxUniqueID = val;
            break; }
            default: {
                static_cast<EffectGameObject*>(obj)->m_targetGroupID = val;
            break;}
        }
        
        if (auto layer = editor::layer()) {
            layer->updateObjectLabel(obj);
        }
    }
    int target(GameObject* obj) {
        return primaryTarget(obj);
    }
    InputType targetType(GameObject* obj) {
        return primaryTargetType(obj);
    }
    void setTarget(GameObject* obj, int val) {
        return setPrimaryTarget(obj, val);
    }

    int secondaryTarget(GameObject* obj) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);
        
        if (!info.secondaryTarget().exists() || id == ObjectID::SpawnTrigger) {
            return 0;
        }

        if (info.category() == Category::Area) {
            const auto specialTarget = static_cast<EffectGameObject*>(obj)->m_specialTarget;

            if (specialTarget) {
                return specialTarget;
            }
        }

        switch (id) {
            case ObjectID::ColorTrigger: [[__fallthrough__]];
            case ObjectID::PulseTrigger: return static_cast<EffectGameObject*>(obj)->m_copyColorID;
            case ObjectID::MoveTrigger: return static_cast<EffectGameObject*>(obj)->m_targetModCenterID;
            case ObjectID::AnimateTrigger: return static_cast<EffectGameObject*>(obj)->m_animationID;
            case ObjectID::CountTrigger: [[__fallthrough__]];
            case ObjectID::InstantCountTrigger: [[__fallthrough__]];
            case ObjectID::TimeTrigger: [[__fallthrough__]];
            case ObjectID::TimeEventTrigger: return static_cast<EffectGameObject*>(obj)->m_itemID;
            case ObjectID::EditSFXTrigger: return static_cast<SFXTriggerGameObject*>(obj)->m_sfxGroup;
            case ObjectID::AreaStopTrigger: return static_cast<EnterEffectObject*>(obj)->m_effectID;
            default: return static_cast<EffectGameObject*>(obj)->m_centerGroupID;
        }
    }
    InputType secondaryTargetType(GameObject* obj) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);

        if (!info.secondaryTarget().exists()) {
            return InputType::None;
        }
        
        if (!info.secondaryTarget().mixed() && !info.secondaryTarget().conditional()) {
            return info.secondaryTarget().type();
        }

        switch(id) {
            case ObjectID::ColorTrigger: [[__fallthrough__]];
            case ObjectID::PulseTrigger: return static_cast<EffectGameObject*>(obj)->m_copyColorID ? InputType::Color : InputType::None;
            case ObjectID::MoveTrigger: return targetModeEnabled(obj) ? InputType::Group : InputType::None;
            default: return InputType::None;
        }
    }
    void setSecondaryTarget(GameObject* obj, int val) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);
        
        if (!info.secondaryTarget().exists() || id == ObjectID::SpawnTrigger) {
            return;
        }

        if (info.category() == Category::Area) {
            auto trigger = static_cast<EffectGameObject*>(obj);

            if (val >= 0) {
                trigger->m_specialTarget = 0;
            }
            else {
                trigger->m_specialTarget = val;

                if (auto layer = editor::layer()) {
                    layer->updateObjectLabel(obj);
                }
                
                return;
            }
        }

        switch (id) {
            case ObjectID::ColorTrigger: [[__fallthrough__]];
            case ObjectID::PulseTrigger: {
                static_cast<EffectGameObject*>(obj)->m_copyColorID = val;
            break; }
            case ObjectID::MoveTrigger: {
                static_cast<EffectGameObject*>(obj)->m_targetModCenterID = val;
            break; }
            case ObjectID::AnimateTrigger: {
                static_cast<EffectGameObject*>(obj)->m_animationID = val;
            break; }
            case ObjectID::CountTrigger: [[__fallthrough__]];
            case ObjectID::InstantCountTrigger: [[__fallthrough__]];
            case ObjectID::TimeTrigger: [[__fallthrough__]];
            case ObjectID::TimeEventTrigger: {
                static_cast<EffectGameObject*>(obj)->m_itemID = val;
            break; }
            case ObjectID::EditSFXTrigger: {
                static_cast<SFXTriggerGameObject*>(obj)->m_sfxGroup = val;
            break; }
            case ObjectID::AreaStopTrigger: {
                static_cast<EnterEffectObject*>(obj)->m_effectID = val;
            break; }
            default: {
                static_cast<EffectGameObject*>(obj)->m_centerGroupID = val;
            break; }
        }

        if (auto layer = editor::layer()) {
            layer->updateObjectLabel(obj);
        }
    }
    int center(GameObject* obj) {
        return secondaryTarget(obj);
    }
    InputType centerType(GameObject* obj) {
        return secondaryTargetType(obj);
    }
    void setCenter(GameObject* obj, int val) {
        return setSecondaryTarget(obj, val);
    }

    int primaryInput(GameObject* obj) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);
        
        if (!info.primaryInput().exists()) {
            return 0;
        }

        if (info.category() == Category::Area || info.category() == Category::EnterEffect) {
            return static_cast<EnterEffectObject*>(obj)->m_effectID;
        }

        switch (id) {
            case ObjectID::MoveTrigger: return static_cast<EffectGameObject*>(obj)->m_targetModCenterID;
            case ObjectID::RotateTrigger: return static_cast<EffectGameObject*>(obj)->m_rotationTargetID;
            case ObjectID::KeyframeAnimationTrigger: return static_cast<EffectGameObject*>(obj)->m_animationID;
            case ObjectID::SFXTrigger: return static_cast<SFXTriggerGameObject*>(obj)->m_sfxUniqueID;
            case ObjectID::EditSongTrigger: [[__fallthrough__]];
            case ObjectID::EditSFXTrigger: return static_cast<EffectGameObject*>(obj)->m_targetGroupID;
            case ObjectID::GradientTrigger: return static_cast<GradientTriggerObject*>(obj)->m_gradientID;
            default: return static_cast<EffectGameObject*>(obj)->m_itemID;
        }
    }
    InputType primaryInputType(GameObject* obj) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);

        if (!info.primaryInput().exists()) {
            return InputType::None;
        }
        
        if (id == ObjectID::MoveTrigger || id == ObjectID::RotateTrigger) {
            return targetModeEnabled(obj) ? InputType::Group : InputType::None;
        }

        return info.primaryInput().type();
    }
    void setPrimaryInput(GameObject* obj, int val) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);
        
        if (!info.primaryInput().exists()) {
            return;
        }

        if (info.category() == Category::Area || info.category() == Category::EnterEffect) {
            static_cast<EnterEffectObject*>(obj)->m_effectID = val;

            return;
        }

        switch (id) {
            case ObjectID::MoveTrigger: {
                static_cast<EffectGameObject*>(obj)->m_targetModCenterID = val;
            break; }
            case ObjectID::RotateTrigger: {
                static_cast<EffectGameObject*>(obj)->m_rotationTargetID = val;
            break; }
            case ObjectID::KeyframeAnimationTrigger: {
                static_cast<EffectGameObject*>(obj)->m_animationID = val;
            break; }
            case ObjectID::SFXTrigger: {
                static_cast<SFXTriggerGameObject*>(obj)->m_sfxUniqueID = val;
            break; }
            case ObjectID::EditSongTrigger: [[__fallthrough__]];
            case ObjectID::EditSFXTrigger: {
                static_cast<EffectGameObject*>(obj)->m_targetGroupID = val;
            break; }
            case ObjectID::GradientTrigger: {
                static_cast<GradientTriggerObject*>(obj)->m_gradientID = val;
            break; }
            default: {
                static_cast<EffectGameObject*>(obj)->m_itemID = val;
            break; }
        }

        if (auto layer = editor::layer()) {
            layer->updateObjectLabel(obj);
        }
    }
    int identifier(GameObject* obj) {
        return primaryInput(obj);
    }
    InputType identifierType(GameObject* obj) {
        return primaryInputType(obj);
    }
    void setIdentifier(GameObject* obj, int val) {
        return setPrimaryInput(obj, val);
    }

    int secondaryInput(GameObject* obj) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);
        
        if (!info.secondaryInput().exists()) {
            return 0;
        }
        
        switch (id) {
            case ObjectID::EditSongTrigger: [[__fallthrough__]];
            case ObjectID::EditSFXTrigger: return static_cast<EffectGameObject*>(obj)->m_centerGroupID;
            case ObjectID::SFXTrigger: return static_cast<SFXTriggerGameObject*>(obj)->m_sfxGroup;
            case ObjectID::AreaTintTrigger: return static_cast<EnterEffectObject*>(obj)->m_tintChannelID;
            default: return static_cast<EffectGameObject*>(obj)->m_itemID2;
        }
    }
    InputType secondaryInputType(GameObject* obj) {
        return get(obj).secondaryInput().type();
    }
    void setSecondaryInput(GameObject* obj, int val) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);
        
        if (!info.secondaryInput().exists()) {
            return;
        }
        
        switch (id) {
            case ObjectID::EditSongTrigger: [[__fallthrough__]];
            case ObjectID::EditSFXTrigger: {
                static_cast<EffectGameObject*>(obj)->m_centerGroupID = val;
            break; }
            case ObjectID::SFXTrigger: {
                static_cast<SFXTriggerGameObject*>(obj)->m_sfxGroup = val;
            break; }
            case ObjectID::AreaTintTrigger: {
                static_cast<EnterEffectObject*>(obj)->m_tintChannelID = val;
            break; }
            default: {
                static_cast<EffectGameObject*>(obj)->m_itemID2 = val;
            break; }
        }

        if (auto layer = editor::layer()) {
            layer->updateObjectLabel(obj);
        }
    }

    bool hasDuration(int id) {
        return get(id).duration();
    }
    bool hasDuration(GameObject* obj) {
        return get(obj).duration();
    }
    float duration(GameObject* obj) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);

        if (!info.duration()) {
            return 0.0f;
        }

        if (info.category() == Category::Shader) {
            auto shader = static_cast<ShaderGameObject*>(obj);

            if (id == ObjectID::ShockWaveShaderTrigger || id == ObjectID::ShockLineShaderTrigger) {
                return shader->m_fadeIn + shader->m_fadeOut;
            }
            else {
                return shader->m_fadeIn;
            }
        }

        if (id == ObjectID::PulseTrigger) {
            auto trigger = static_cast<EffectGameObject*>(obj);

            return trigger->m_fadeInDuration + trigger->m_holdDuration + trigger->m_fadeOutDuration;
        }

        return static_cast<EffectGameObject*>(obj)->m_duration;
    }  
    void setDuration(GameObject* obj, float duration) {
        const auto id = obj->m_objectID;

        const auto& info = get(id);

        if (!info.duration()) {
            return;
        }

        if (info.category() == Category::Shader || id == ObjectID::PulseTrigger) {
            return;
        }

        static_cast<EffectGameObject*>(obj)->m_duration = duration;

        if (auto layer = editor::layer()) {
            layer->m_drawGridLayer->m_updateTimeMarkers = true;
        }
    } 
    bool hasEasing(int id) {
        return get(id).easing();
    }
    bool hasEasing(GameObject* obj) {
        return get(obj).easing();
    }
    EasingType easing(GameObject* obj) {
        if (!hasEasing(obj)) {
            return EasingType::None;
        }

        if (get(obj).category() == Category::Area || get(obj).category() == Category::EditArea) {
            return static_cast<EnterEffectObject*>(obj)->m_easingInType;
        }
        else {
            return static_cast<EffectGameObject*>(obj)->m_easingType;
        }
    }
    void setEasing(GameObject* obj, EasingType easing) {
        if (!hasEasing(obj)) {
            return;
        }

        if (get(obj).category() == Category::EditArea) {
            static_cast<EnterEffectObject*>(obj)->m_easingInType = easing;
        }
        else if (get(obj).category() == Category::Area) {
            auto trigger = static_cast<EnterEffectObject*>(obj);

            if (!trigger->m_easeOutEnabled) {
                trigger->m_easingInType = easing;
            }
        }
        else {
            static_cast<EffectGameObject*>(obj)->m_easingType = easing;
        }
    }

    bool hasLabel(int id) {
        return get(id).hasLabel();
    }
    bool hasLabel(GameObject* obj) {
        return get(obj).hasLabel();
    }
    LabelType labelType(int id) {
        return get(id).labelType();
    }
    LabelType labelType(GameObject* obj) {
        return get(obj).labelType();
    }

    Category category(int id) {
        return get(id).category();
    }
    Category category(GameObject* obj) {
        return get(obj).category();
    }

    ccColor3B spriteColor(int id) {
        return get(id).color();
    }
    ccColor3B spriteColor(GameObject* obj) {
        return spriteColor(obj->m_objectID);
    }

    bool activateGroup(GameObject* obj) {
        return is(obj) ? static_cast<EffectGameObject*>(obj)->m_activateGroup : false;
    }
    bool targetModeEnabled(GameObject* obj) {
        switch (obj->m_objectID) {
            case ObjectID::ShockWaveShaderTrigger: [[__fallthrough__]];
            case ObjectID::ShockLineShaderTrigger: [[__fallthrough__]];
            case ObjectID::RadialBlurShaderTrigger: [[__fallthrough__]];
            case ObjectID::BulgeShaderTrigger: return static_cast<ShaderGameObject*>(obj)->m_useX;
            case ObjectID::StaticCameraTrigger: return static_cast<CameraTriggerGameObject*>(obj)->m_followObject;
            case ObjectID::MoveTrigger: [[__fallthrough__]];
            case ObjectID::RotateTrigger: return static_cast<EffectGameObject*>(obj)->m_useMoveTarget || static_cast<EffectGameObject*>(obj)->m_isDirectionFollowSnap360;
            default: return false;
        }
    }
}