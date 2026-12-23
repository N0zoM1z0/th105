#include "battle/collision/Collision.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/GameMode.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/SharedBattle.hpp"
#include "input/InputSelection.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "battle/BattleState.hpp"

namespace th105 {

void PracticeSettings::apply_to_fighters()
{
    Character *fighters[2] = {g_scene_renderer->fighters[0], g_scene_renderer->fighters[1]};
    if (get_game_mode() == GAME_MODE_PRACTICE) {
        switch (guard_policy) {
        case PracticeGuardAuto:
            dummy_guard_start_allowed = 1;
            break;
        case PracticeGuardOff:
            dummy_guard_start_allowed = 0;
            break;
        case PracticeGuardStanding:
            dummy_guard_start_allowed = 1;
            break;
        case PracticeGuardCrouching:
            dummy_guard_start_allowed = 1;
            break;
        case PracticeGuardAfterHit:
            if (static_cast<unsigned char>(is_in_guard_or_recovery_range(fighters[1])))
                dummy_guard_start_allowed = 0;
            else if (is_in_hit_reaction(fighters[1]))
                dummy_guard_start_allowed = 1;
            else if (is_in_basic_movement_range(fighters[0]) &&
                     is_in_basic_movement_range(fighters[1]))
                dummy_guard_start_allowed = 0;
            break;
        }
        if (is_in_basic_movement_range(fighters[0])) {
            fighters[0]->attack_state.health = fighters[0]->attack_state.max_health;
            fighters[0]->max_spirit = FullSpiritCapacity;
            fighters[0]->spirit = FullSpiritCapacity;
            fighters[0]->spirit_regen_delay = 0;
            fighters[0]->orb_repair_progress = 0;
        }
        if (is_in_basic_movement_range(fighters[1])) {
            fighters[1]->attack_state.health = fighters[1]->attack_state.max_health;
            int spirit = g_practice_settings->dummy_spirit_fifths * FullSpiritCapacity / 5;
            if (fighters[1]->spirit < spirit)
                spirit = fighters[1]->spirit;
            fighters[1]->spirit = spirit;
            fighters[1]->max_spirit = FullSpiritCapacity;
            fighters[1]->orb_repair_progress = 0;
        }
        int mode;
        if (weather_choice != 0) {
            mode = weather_choice - 1;
            g_weather_timer = 999;
        } else {
            mode = WEATHER_NONE;
            g_weather_timer = 0;
        }
        if (mode != g_weather)
            set_weather(mode, 1);
        if (dummy_stance == PracticeStancePlayerTwo) {
            if (fighters[1]->input_binding == 0) {
                rebind_selected_input(1, 1);
                if (get_selected_input(1)) {
                    get_player_slot_record(1)->select_input_source(get_selected_input_source(1));
                    fighters[1]->input_binding = &get_player_slot_record(1)->input_link;
                }
            }
        } else
            fighters[1]->input_binding = 0;
        return;
    }
    if (weather_locked != 0)
        g_weather_timer = 999;
    if (versus_refill == 1) {
        for (int i = 0; i < 2; ++i) {
            Character *fighter = fighters[i];
            if (!is_in_hit_reaction(fighter))
                fighter->attack_state.health = fighter->attack_state.max_health;
            if (is_in_basic_movement_range(fighter)) {
                fighter->max_spirit = FullSpiritCapacity;
                fighter->spirit = FullSpiritCapacity;
                fighter->spirit_regen_delay = 0;
                fighter->orb_repair_progress = 0;
            }
        }
    }
}
}
