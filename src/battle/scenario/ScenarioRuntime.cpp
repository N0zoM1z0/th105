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
    actors.clear();
    system_effects.release_all_tracked_objects();
    script.clear_commands();
}

} // namespace th105

namespace th105 {

void CScenarioData::reset_runtime_state()
{
    std::map<std::string, ScenarioTextEntryDC>::iterator it =
        actors.begin();
    while (it != actors.end()) {
        ScenarioTextEntryDC &entry = it->second;
        entry.slide_out_frames = 30;
        entry.slide_distance = 400;
        entry.value_0c4 = 0;
        entry.unfocused_offset = 0;
        entry.visible = 0;
        entry.show_requested = 0;
        entry.focused = 0;
        entry.system_command_pending = 0;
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
    if (visible == 0)
        return;

    if (focused)
        sprite_004.set_color(0xffffffffu);
    else
        sprite_004.set_color(0x80ffffffu);

    sprite_004.render(
        static_cast<float>(
            static_cast<double>(base_x) -
            ((1.0 - lookup_orientation_cosine(3 * slide_out_frames)) *
                 slide_distance + unfocused_offset) * facing),
        static_cast<float>(value_0c4 + base_y + unfocused_offset));
}

} // namespace th105


namespace th105 {

int ScenarioTextEntryDC::update_dynamic_state()
{
    if (show_requested) {
        if (slide_out_frames > 0)
            --slide_out_frames;
        visible = 1;
    } else if (slide_out_frames < 30) {
        ++slide_out_frames;
        if (slide_out_frames >= 30)
            visible = 0;
    }

    if (focused) {
        if (unfocused_offset > 0)
            unfocused_offset -= 2;
    } else if (unfocused_offset < 20) {
        unfocused_offset += 2;
    }
    return unfocused_offset;
}

} // namespace th105
