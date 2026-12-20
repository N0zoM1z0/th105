#include "ScenarioData.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

ScenarioRenderEntry9C::~ScenarioRenderEntry9C()
{
    g_title_resource_manager.release_title_resource_handle(
        resource_handle);
}

void CScenarioData::trim_render_entries_and_begin_fade()
{
    int fade_step = 20;
    if (advance_without_input)
        fade_step = 4;

    while (dialogue_text_layers.size() > 1)
        dialogue_text_layers.pop_front();

    if (!dialogue_text_layers.empty())
        dialogue_text_layers.front().delta = -fade_step;
}

void CScenarioData::rebuild_text(std::string *text)
{
    while (dialogue_text_layers.size() > 1)
        dialogue_text_layers.pop_front();
    dialogue_text_layers.push_back(ScenarioRenderEntry9C());
    dialogue_text_layers.back().resource_handle =
        g_title_resource_manager.create_text_texture(
            text->c_str(), &dialogue_font, 1024, 128, 0, 0);
    dialogue_text_layers.back().sprite_004.set_texture_options(
        dialogue_text_layers.back().resource_handle, 0, 0, 640, 80, -32, 0);
    dialogue_text_layers.back().sprite_004.set_color(0x00ffffffu);
    dialogue_text_layers.back().delta =
        static_cast<signed char>(dialogue_text_fade_in_step);
}

} // namespace th105
