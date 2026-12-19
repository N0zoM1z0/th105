#include "battle/collision/Collision.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>

namespace th105 {
struct PresentationFighterView {
    unsigned char unknown_000[0x6a0];
    short texture_duration;
};
struct PresentationInputView {
    void update_428260();
};
extern PresentationInputView *g_battle_input_gate;
extern int g_pair_state;

void CBattleManagerBase::update_presentation()
{
    if (reinterpret_cast<PresentationFighterView *>(fighters[0])->texture_duration != 0 ||
        reinterpret_cast<PresentationFighterView *>(fighters[1])->texture_duration != 0)
        g_battle_object_manager->effect_level_delta = -10;
    if (get_game_mode() != GAME_MODE_NETWORK_CLIENT &&
        get_game_mode() != GAME_MODE_NETWORK_WATCH)
        g_battle_input_gate->update_428260();
    g_effect_sink->unknown_14();
    g_battle_object_manager->update_background_runtime();
    ++g_pair_state;
}
}
