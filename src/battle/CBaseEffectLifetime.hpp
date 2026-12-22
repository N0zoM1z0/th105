#pragma once
#include "engine/CRenderer.hpp"

namespace th105 {

struct D3DXEffectInterface;

class CBaseEffect : public IRestore {
public:
    CBaseEffect();
    ~CBaseEffect();
    virtual void on_device_lost();
    virtual void on_device_reset();

    bool initialize(const void *data, unsigned size);
    void shutdown();
    D3DXEffectInterface *effect() const { return effect_; }

private:
    D3DXEffectInterface *effect_;
};

typedef char CBaseEffectSize[sizeof(CBaseEffect) == 8 ? 1 : -1];
extern CBaseEffect g_battle_effect;
void __cdecl initialize_scene_auxiliary();
void __cdecl shutdown_scene_auxiliary();

} // namespace th105
