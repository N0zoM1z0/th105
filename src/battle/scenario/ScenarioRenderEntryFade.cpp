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
    if (state_511)
        fade_step = 4;

    while (render_entries_350.size() > 1)
        render_entries_350.pop_front();

    if (!render_entries_350.empty())
        render_entries_350.front().delta = -fade_step;
}

void CScenarioData::rebuild_text(std::string *text)
{
    while (render_entries_350.size() > 1)
        render_entries_350.pop_front();
    render_entries_350.push_back(ScenarioRenderEntry9C());
    render_entries_350.back().resource_handle = g_title_resource_manager.create_text_texture(
        text->c_str(), &dialogue_font, 1024, 128, 0, 0);
    render_entries_350.back().sprite_004.set_texture_options(
        render_entries_350.back().resource_handle, 0, 0, 640, 80, -32, 0);
    render_entries_350.back().sprite_004.set_color(0x00ffffffu);
    render_entries_350.back().delta = static_cast<signed char>(field_520);
}

typedef char RebuildFontOffset[offsetof(CScenarioData, dialogue_font) == 0x68 ? 1 : -1];
typedef char RebuildEntriesOffset[offsetof(CScenarioData, render_entries_350) == 0x350 ? 1 : -1];
typedef char RebuildFadeOffset[offsetof(CScenarioData, field_520) == 0x520 ? 1 : -1];

} // namespace th105
