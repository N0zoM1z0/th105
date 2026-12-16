#pragma once
#include "engine/RenderModeManager.hpp"

namespace th105 {

struct D3DXEffectInterface;

class BattleBaseEffect : public DeviceResetListener {
public:
    BattleBaseEffect();
    ~BattleBaseEffect();
    virtual void on_device_lost();
    virtual void on_device_reset();

    bool initialize(const void *data, unsigned size);
    void shutdown();
    D3DXEffectInterface *effect() const { return effect_04; }

private:
    D3DXEffectInterface *effect_04;
};

typedef char BattleBaseEffectSize[sizeof(BattleBaseEffect) == 8 ? 1 : -1];
extern BattleBaseEffect g_battle_effect;
void __cdecl initialize_scene_auxiliary_6654a0();
void __cdecl shutdown_scene_auxiliary_6654c0();

} // namespace th105
