#include "InfoManager.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/RenderModeManager.hpp"
#include "ui/design/DesignObjects.hpp"

namespace th105 {

float __cdecl lookup_orientation_cosine(int angle);
extern short g_weather_timer;
extern int g_weather;

void CInfoManagerNormal::update_info()
{
    SpellCardBanner *long_record = spell_banners;
    ComboCounter *short_record = combo_counters;
    PlayerInfoPanel *battle_record = records;
    for (int count = 2; count != 0; --count) {
        battle_record->update_runtime();
        short_record->update();
        long_record->update();
        ++short_record;
        ++battle_record;
        ++long_record;
    }

    weather_seconds = static_cast<float>(g_weather_timer) / 10.0f;
    weather_numbers[0]->enabled = g_weather == WEATHER_NONE;
    weather_numbers[1]->enabled = g_weather != WEATHER_NONE;
    hud_effects.update_effects();
    ++update_ticks;
}

void CInfoManagerStory::update_info()
{
    player_panel.update_runtime();
    opponent_panel.update_story();

    SpellCardBanner *long_record = spell_banners;
    ComboCounter *short_record = combo_counters;
    for (int count = 2; count != 0; --count) {
        short_record->update();
        long_record->update();
        ++short_record;
        ++long_record;
    }

    hud_effects.update_effects();
    ++update_ticks;
}

void CInfoManagerStory::bind_story_values_471d00()
{
    opponent_panel.bind_story_values_471a80();
}

void CInfoManagerStory::render_info()
{
    g_render_mode_manager.set_cull_mode(D3DCullNone);
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);

    const float shift = static_cast<float>(
        (1.0f - lookup_orientation_cosine(
            slide_progress * 3)) * 200.0);
    const float negative_shift = -shift;

    fighter_portraits[0]->render(0.0f, negative_shift);
    fighter_portraits[1]->render(640.0f, negative_shift);
    upper.render_offset(0.0f, negative_shift);
    lower.render_offset(0.0f, shift);

    InfoEffectManager *effect = &hud_effects;
    effect->render_effects_for_layer(2);
    combo_counters[0].render();
    combo_counters[1].render();
    player_panel.render_hand(shift);
    opponent_panel.render(shift);
    spell_banners[0].render();
    spell_banners[1].render();
    effect->render_effects_for_layer(1);
    effect->render_effects_for_layer(0);
}

} // namespace th105
