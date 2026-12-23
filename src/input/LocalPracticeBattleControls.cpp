#include "battle/BattleController.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/GameMode.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/SharedBattle.hpp"
#include "input/BattleControlWord.hpp"
#include "input/DirectInputScanCodes.hpp"
#include "battle/BattleState.hpp"

namespace th105 {
struct CNetworkBase;

namespace {
enum TrainingScanCode {
    ToggleRefillKey = ScanF1,
    FillHandsKey = ScanF2,
    CycleHandsKey = ScanF3,
    NextWeatherKey = ScanF5,
    PreviousWeatherKey = ScanF6,
    ClearWeatherKey = ScanF7
};
} // namespace

void PracticeSettings::handle_function_keys()
{
    if (get_network_session())
        return;
    if (get_game_mode() == GAME_MODE_VS_COM || get_game_mode() == GAME_MODE_VS_PLAYER) {
        if (is_menu_initial_press(ClearWeatherKey, 0, 0, 0)) {
            weather_locked = 0;
            g_weather_timer = 0;
            set_weather(WEATHER_NONE, 1);
        }
        if (is_menu_initial_press(PreviousWeatherKey, 0, 0, 0)) {
            weather_locked = 1;
            set_weather((g_weather + (FIXED_WEATHER_COUNT - 1)) % FIXED_WEATHER_COUNT, 1);
        }
        if (is_menu_initial_press(NextWeatherKey, 0, 0, 0)) {
            weather_locked = 1;
            set_weather((g_weather + 1) % FIXED_WEATHER_COUNT, 1);
        }
        if (is_menu_initial_press(ToggleRefillKey, 0, 0, 0))
            versus_refill = (versus_refill + 1) % 2;
    }
    if (get_game_mode() == GAME_MODE_VS_COM || get_game_mode() == GAME_MODE_VS_PLAYER ||
        get_game_mode() == GAME_MODE_PRACTICE) {
        if (is_in_hit_reaction(g_scene_renderer->fighters[0]) ||
            is_in_hit_reaction(g_scene_renderer->fighters[1]))
            return;
        if (is_menu_initial_press(CycleHandsKey, 0, 0, 0)) {
            int count = StandardHandCapacity;
            do {
                g_scene_renderer->fighters[0]->discard_front_hand_entry();
                g_scene_renderer->fighters[1]->discard_front_hand_entry();
            } while (--count != 0);
            g_scene_renderer->fighters[0]->spell_deck.reset_draw_queue(1);
            g_scene_renderer->fighters[1]->spell_deck.reset_draw_queue(1);
        }
        if (is_menu_initial_press(FillHandsKey, 0, 0, 0)) {
            int count = StandardHandCapacity;
            do {
                g_scene_renderer->fighters[0]->draw_card_into_hand();
                g_scene_renderer->fighters[1]->draw_card_into_hand();
            } while (--count != 0);
        }
    }
}
}
