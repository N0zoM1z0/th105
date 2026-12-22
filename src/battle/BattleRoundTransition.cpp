#include "ui/scene/SceneTransitionState.hpp"
#include <string>
#include "battle/info/InfoManager.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "battle/BattleController.hpp"
#include "battle/BattleManagerStory.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"

#include "ui/menu/MenuContinueEnd.hpp"
#include <new>

namespace th105 {

void __fastcall reset_fighter_round_counters(Character *fighter);

extern unsigned char g_battle_stage;
unsigned char __cdecl start_async_engine_scene_load(int scene);
void __cdecl install_menu_object(void *object);

void CBattleManagerStory::enter_battle_phase(int phase)
{
    battle_phase = phase;
    switch (phase) {
    case BattlePhaseEntrance:
        damage_rank_delta = 0;
        time_rank_delta = 0;
        spell_rank_delta = 0;
        player_defeated_in_segment = 0;
        fighters[0]->attack_state.round_damage = 0;
        break;
    case BattlePhaseRoundIntro:
        reset_fighter_round_counters(fighters[0]);
        reset_fighter_round_counters(fighters[1]);
        info_manager->publish_transition_effect(InfoEffectObject::StoryRoundIntro);
        info_manager->show_bgm_banner(480.0f);
        break;
    case BattlePhaseFight:
        fighters[0]->phase_ready = 0;
        fighters[1]->phase_ready = 0;
        break;
    case BattlePhaseKnockout:
        fighters[0]->phase_ready = fighters[0]->defeat_state == FighterDefeatNone;
        fighters[1]->phase_ready = fighters[1]->defeat_state == FighterDefeatNone;
        round_transition_code = StoryRoundTransitionFullRate;
        if (fighters[1]->defeat_state != FighterDefeatNone) {
            round_transition_code = g_battle_phase_block->consume_transition_code();
            switch (static_cast<signed char>(round_transition_code)) {
            case StoryRoundTransitionFullRate:
                info_manager->publish_transition_effect(InfoEffectObject::KnockoutBurst);
                break;
            case StoryRoundTransitionQuarterRate120:
                info_manager->publish_transition_effect(InfoEffectObject::StoryKnockoutBanner);
                break;
            case StoryRoundTransitionQuarterRate180:
                info_manager->publish_transition_effect(InfoEffectObject::MatchKnockoutBanner);
                break;
            }
        } else if (fighters[0]->defeat_state != FighterDefeatNone) {
            info_manager->publish_transition_effect(InfoEffectObject::KnockoutBurst);
        }
        break;
    case BattlePhaseMatchEnd:
        if (fighters[0]->lost_match == 0 &&
            g_battle_phase_block != 0 &&
            g_battle_phase_block->page_index < g_battle_phase_block->page_count) {
            start_async_engine_scene_load(SceneLoadStoryOpponent);
        }
        info_manager->publish_transition_effect(InfoEffectObject::MatchKnockoutBanner);
        break;
    case BattlePhaseResult:
        if (fighters[0]->lost_match != 0) {
            if (g_battle_stage == 6) {
                enter_battle_phase(BattlePhaseEndMenu);
                break;
            }
            g_battle_phase_block->select_script_label(std::string("Lose"));
        } else {
            g_battle_phase_block->select_script_label(std::string("Win"));
        }
        break;
    case BattlePhaseEndMenu:
        if (remaining_continues > 0) {
            install_menu_object(new CMenuContinue(this));
        } else {
            install_menu_object(new CMenuEnd(this));
        }
        break;
    }
    frame_counter = 0;
}

} // namespace th105
