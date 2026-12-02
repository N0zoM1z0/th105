#include "ScenarioTextRebuild.hpp"
#include "ui/Title.hpp"

namespace th105 {
RebuildEntryView::~RebuildEntryView()
{
    g_title_resource_manager.release_title_resource_handle(resource_handle_000);
}
void ScenarioTextRebuildView::rebuild_text(std::string *text)
{
    while(entries_350.size()>1) entries_350.pop_front();
    entries_350.push_back(RebuildEntryView());
    entries_350.back().resource_handle_000=g_title_resource_manager.create_text_texture(
        text->c_str(),&font_068,1024,128,0,0);
    entries_350.back().sprite_004.set_texture_options(
        entries_350.back().resource_handle_000,0,0,640,80,-32,0);
    entries_350.back().sprite_004.set_color(0x00ffffffu);
    entries_350.back().delta_099=static_cast<signed char>(fade_step_520);
}
}
