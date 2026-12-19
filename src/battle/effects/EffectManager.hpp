#pragma once

#include "characters/TObjectManagerBase.hpp"
#include "battle/effects/EffectResourceGroup.hpp"

#include <deque>
#include <map>
#include <vector>
#include "engine/TextureHandleValue.hpp"


class CSelectObject;
class WeatherEffectObject;
class EffectObject;
class InfoEffectObject;
class EffectObjectBase;


class IEffectManager {
public:
    // Current CEffectManager<T> destructors inline this trivial primary-base
    // lifetime as a direct IEffectManager-vptr restore.
    virtual ~IEffectManager() {}

    void load_effect_resource(const char *path);
};


typedef std::deque<th105::EffectResourceGroup> EffectResourceDeque;
typedef std::map<int, th105::EffectResourceGroup *> EffectResourceMap;


template <typename ObjectType>
class CEffectManager : public IEffectManager,
                       public TObjectManagerBase<ObjectType, EffectObjectBase> {
public:
    CEffectManager();
    virtual ~CEffectManager();

    virtual void load_effect_resource_and_preallocate(
        const char *path, unsigned target_count);
    virtual void clear_effects_and_resources();
    virtual ObjectType *spawn_effect(
        short effect_id,
        float x,
        float y,
        unsigned char facing,
        unsigned char spawn_flag,
        int spawn_context);
    virtual void release_all_effects();
    virtual void update_effects();
    virtual void render_effects_for_layer(signed char layer);
    virtual void on_effect_manager_idle();
    virtual void clear_effect_context(int context);

    // VC8 checked containers observed at +0x64, +0x74, and +0x88.
    std::vector<th105::DesignTextureHandle> resources_64;
    EffectResourceDeque owned;
    EffectResourceMap lookup;
};


typedef char IEffectManager_size_must_be_0x04[
    sizeof(IEffectManager) == 0x04 ? 1 : -1];
typedef char EffectResourceDequeSize[sizeof(EffectResourceDeque) == 0x14 ? 1 : -1];
typedef CEffectManager<CSelectObject> SelectEffectManager;
typedef char SelectEffectResources[offsetof(SelectEffectManager, resources_64) == 0x64 ? 1 : -1];
typedef char SelectEffectBlocks[offsetof(SelectEffectManager, owned) == 0x74 ? 1 : -1];
typedef char SelectEffectLookup[offsetof(SelectEffectManager, lookup) == 0x88 ? 1 : -1];
typedef char SelectEffectManagerSize[sizeof(SelectEffectManager) == 0x94 ? 1 : -1];
