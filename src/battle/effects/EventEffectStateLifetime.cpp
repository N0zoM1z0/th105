#include "battle/effects/EventEffectStateData.hpp"
#include "battle/effects/EffectManager.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "battle/effects/EventEffectState.hpp"

#include <deque>
#include <map>
#include <stddef.h>
#include <vector>

namespace th105 {

typedef char
    EventEffect_resources_off[(offsetof(EventEffectStateData, resources) == 0x08) ? 1 : -1];
typedef char EventEffect_sprites_off[(offsetof(EventEffectStateData, sprites) == 0x18) ? 1 : -1];
typedef char
    EventEffect_background_off[(offsetof(EventEffectStateData, sky_layers) == 0x28) ? 1 : -1];
typedef char
    EventEffect_rows_off[(offsetof(EventEffectStateData, sky_ids_by_stage) == 0x3c) ? 1 : -1];
typedef char EventEffect_emitter_off[(offsetof(EventEffectStateData, emitter) == 0x48) ? 1 : -1];
typedef char
    EventEffect_x_off[(offsetof(EventEffectStateData, target_background_red) == 0xdc) ? 1 : -1];
typedef char
    EventEffect_z_off[(offsetof(EventEffectStateData, target_background_blue) == 0xe4) ? 1 : -1];
typedef char EventEffect_size[(sizeof(EventEffectStateData) == 0xe8) ? 1 : -1];

EventEffectStateData::EventEffectStateData()
{
    g_event_effect_state = this;
}

EventEffectStateData::~EventEffectStateData()
{
}

} // namespace th105
