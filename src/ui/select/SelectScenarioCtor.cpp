#include "SelectScenario.hpp"
#include "ui/design/DesignObjects.hpp"

#include "input/InputSelection.hpp"
#include "config/ScoreData.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "characters/CharacterIds.hpp"

template __declspec(noinline) void std::vector<int>::push_back(const int &);

extern "C" const char select_background_path[];
extern "C" const char select_clear_path[];
extern "C" const char select_character_name_path[];
extern "C" const char select_design_path[];

namespace th105 {

CSelectScenario::CSelectScenario()
    : backdrop_texture(0), clear_badge_texture(0), scenario_name_texture(0), stand_texture(0)
{
    unsigned int width;
    unsigned int height;

    backdrop_texture = g_title_resource_manager.load_texture(
        select_background_path, &width, &height);
    backdrop.set_texture(backdrop_texture, 0, 0, width, height);

    clear_badge_texture = g_title_resource_manager.load_texture(
        select_clear_path, &width, &height);
    clear_badge.set_texture(clear_badge_texture, 0, 0, width, height);

    scenario_name_texture = g_title_resource_manager.load_texture(
        select_character_name_path, &width, &height);
    scenario_name_tiles.set_texture(scenario_name_texture, 0, 0, width, 64);

    profile_name_sprite = &get_player_slot_record(0)->name_sprite;

    scenario_ids.clear();
    long scenario_id = 0;
    do {
        ScoreData *score = get_score_data();
        if (score->story_route_available[scenario_id] != 0)
            scenario_ids.push_back(static_cast<int>(scenario_id));
        ++scenario_id;
    } while (scenario_id < CharacterCount);
    scenario_count = scenario_ids.size();

    scenario_design.load(select_design_path);
    scenario_design.find_object(&scenario_list_anchor, 200);
    scenario_design.bind_object_alt(&profile_info_anchor, 300);
    profile_info_anchor->enabled = true;

    int index = 0;
    do {
        scenario_design.bind_object_alt(&scenario_widgets[index], index + 500);
        scenario_widgets[index]->enabled = true;
        ++index;
    } while (index < 3);

    scenario_design.find_object_inlined(&clear_badge_anchor, 100);

    index = 0;
    do {
        scenario_design.find_object(&difficulty_indicators[index], index + 600);
        ++index;
    } while (index < 4);

    list_scroll_start_offset = 0.0f;
    list_row_offset = 0.0f;
    list_scroll_ticks = 0;
    guide.load(92);
    guide.visible = true;
}

} // namespace th105
