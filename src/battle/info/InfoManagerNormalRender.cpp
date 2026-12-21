#include "engine/Sprite.hpp"
#include "battle/GameMode.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/info/InfoManager.hpp"
#include "engine/RenderModeManager.hpp"
#include "input/InputSelection.hpp"
#include "network/NetworkOwners.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "ui/design/UiPrimitives.hpp"

#include <string>
#include <string.h>

namespace th105 {

float __cdecl lookup_orientation_cosine(int angle);

// Reached through an inline accessor: calling get_player_slot_record
// directly leaves VC8 computing &display_name once more before the second call.
static __forceinline PlayerSlotRecord *player_slot(unsigned slot)
{
    return get_player_slot_record(slot);
}

// The second player's name in a network session, drawn right-aligned.
static __forceinline const char *network_profile_name(CNetworkBase *session)
{
    return session->profile.names[1];
}

static const unsigned int UpperDesignBeforeLowerHud = 26;

void CInfoManagerNormal::render_info()
{
    g_render_mode_manager.set_cull_mode(D3DCullNone);
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);

    const float shift = static_cast<float>(
        (1.0f - lookup_orientation_cosine(
            slide_progress * 3)) * 200.0);
    const float negative_shift = -shift;

    fighter_portraits[0]->render(0.0f, negative_shift);
    fighter_portraits[1]->render(640.0f, negative_shift);

    if (g_scene_renderer->fighters[0]->fighter_category == FighterCategoryLinked) {
        if (get_network_session() != 0) {
            unsigned name_length = strlen(network_profile_name(get_network_session()));
            get_network_session()->sprites[0].render(
                    static_cast<float>(
                        212.0 - static_cast<float>(static_cast<float>(name_length) * 7.0)),
                    8.0f - shift);
        } else if (get_session_setup_option() != SESSION_REPLAY_PLAYBACK) {
            unsigned name_length = player_slot(0)->display_name.size();
            player_slot(0)->name_sprite.render(
                static_cast<float>(
                    212.0 - static_cast<float>(static_cast<float>(name_length) * 7.0)),
                8.0f - shift);
        }
    }

    if (g_scene_renderer->fighters[1]->fighter_category == FighterCategoryLinked) {
        if (get_network_session() != 0) {
            get_network_session()->sprites[1].render(428.0f, 8.0f - shift);
        } else if (get_session_setup_option() != SESSION_REPLAY_PLAYBACK) {
            player_slot(1)->name_sprite.render(428.0f, 8.0f - shift);
        }
    }

    upper.render_offset_through(0.0f, negative_shift, UpperDesignBeforeLowerHud);
    lower.render_offset(0.0f, shift);

    InfoEffectManager *effect = &hud_effects;
    effect->render_effects_for_layer(2);
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    combo_counters[0].render();
    combo_counters[1].render();
    records[0].render_hand(shift);
    records[1].render_hand(shift);
    spell_banners[0].render();
    spell_banners[1].render();
    effect->render_effects_for_layer(1);
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    upper.render_offset(0.0f, negative_shift);
    effect->render_effects_for_layer(0);
}

} // namespace th105
