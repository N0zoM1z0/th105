#include "ScenarioData.hpp"

template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);

namespace th105 {

void CScenarioData::configure(CInputManager *input)
{
    input_064 = input;
    TextFontConfig128 *config = &dialogue_font_config;
    dialogue_window_argb = static_cast<int>(0x80000000u);

    config->colors[0] = 0xff;
    config->colors[2] = 0xff;
    config->colors[4] = 0xff;
    config->colors[1] = 0xc8;
    config->colors[3] = 0xc8;
    config->colors[5] = 0xc8;

    dialogue_font.configure(config);
    result_resources.reset();
}

void CScenarioData::set_effect_color_bytes(
    unsigned char red, unsigned char green, unsigned char blue)
{
    TextFontConfig128 *config = &dialogue_font_config;
    config->colors[0] = 0xff;
    config->colors[2] = 0xff;
    config->colors[4] = 0xff;
    config->colors[1] = red;
    config->colors[3] = green;
    config->colors[5] = blue;
    dialogue_font.configure(config);
}

void CScenarioData::clear_runtime()
{
    text_entries.clear();
    system_effects.release_all_tracked_objects();
    script.clear_commands();
}

} // namespace th105

namespace th105 {

void CScenarioData::reset_runtime_state()
{
    std::map<std::string, ScenarioTextEntryDC>::iterator it =
        text_entries.begin();
    while (it != text_entries.end()) {
        ScenarioTextEntryDC &entry = it->second;
        entry.value_0cc = 30;
        entry.value_0c0 = 400;
        entry.value_0c4 = 0;
        entry.value_0c8 = 0;
        entry.flag_0d9 = 0;
        entry.flag_0d6 = 0;
        entry.flag_0d7 = 0;
        entry.flag_0d8 = 0;
        ++it;
    }

    command_dispatch_paused = 0;
    dialogue_window_requested = 0;
    scenario_end_pending = 0;
    state_50e = 0;
    dialogue_page_reset_pending = 0;
    advance_without_input = 0;
    staff_roll_requested = 0;
    dialogue_markup.assign("", 0u);
    dialogue_color_open_tag.assign("", 0u);
    dialogue_speaker_key.assign("", 0u);
    dialogue_window_half_height = 0;
    script_sleep_frames = 0;
    advance_delay_frames = 0;
    dialogue_text_fade_in_step = 20;
    render_entries_338.clear();
    render_entries_344.clear();
    dialogue_text_layers.clear();
    system_effects.release_all_tracked_objects();
}

} // namespace th105

namespace th105 {

float __cdecl lookup_orientation_cosine(int angle);

void ScenarioTextEntryDC::render_dynamic()
{
    if (flag_0d9 == 0)
        return;

    if (flag_0d7)
        sprite_004.set_color(0xffffffffu);
    else
        sprite_004.set_color(0x80ffffffu);

    sprite_004.render(
        static_cast<float>(
            static_cast<double>(value_0b8) -
            ((1.0 - lookup_orientation_cosine(3 * value_0cc)) *
                 value_0c0 + value_0c8) * flag_0d5),
        static_cast<float>(value_0c4 + value_0bc + value_0c8));
}

} // namespace th105


namespace th105 {

int ScenarioTextEntryDC::update_dynamic_state()
{
    if (flag_0d6) {
        if (value_0cc > 0)
            --value_0cc;
        flag_0d9 = 1;
    } else if (value_0cc < 30) {
        ++value_0cc;
        if (value_0cc >= 30)
            flag_0d9 = 0;
    }

    if (flag_0d7) {
        if (value_0c8 > 0)
            value_0c8 -= 2;
    } else if (value_0c8 < 20) {
        value_0c8 += 2;
    }
    return value_0c8;
}

} // namespace th105
