#include "battle/info/InfoManagerResources.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "battle/collision/Collision.hpp"
// Exact 323-byte Story HUD update; see docs/STORY_INFO_SOURCE_2026_11_03.md.
namespace th105 {
// These cells belong to the same Character installed by Story binding.
typedef char story_health_offset[offsetof(Character, attack_state.health) == 0x174 ? 1 : -1];
typedef char story_maximum_offset[offsetof(Character, attack_state.max_health) == 0x176 ? 1 : -1];
typedef char story_secondary_offset[offsetof(Character, health_bar_target) == 0x47c ? 1 : -1];
typedef char story_timer_offset[offsetof(Character, story_time_remaining_frames) == 0x64c ? 1 : -1];
typedef char story_duration_offset[offsetof(Character, story_time_limit_frames) == 0x650 ? 1 : -1];
// The Story HUD has no extra spell-card render pass (0x0044E8E0).
void StoryInfoRecord80::render(float) {}

void StoryInfoRecord80::update_story()
{
    Character *fighter=story_fighter;
    if(story_health<fighter->attack_state.health){
        story_health=(story_health+fighter->attack_state.max_health/120<fighter->attack_state.health)?(story_health+fighter->attack_state.max_health/120):fighter->attack_state.health;
    }else story_health=fighter->attack_state.health;
    if(gauge>fighter->health_bar_target){
        gauge=(gauge-fighter->attack_state.max_health/120>fighter->health_bar_target)?(gauge-fighter->attack_state.max_health/120):fighter->health_bar_target;
    }else gauge=fighter->health_bar_target;
    if (fighter->story_time_remaining_frames >= 0) {
        story_time_remaining_seconds = static_cast<float>(fighter->story_time_remaining_frames / 60.0);
        if (fighter->story_time_limit_frames - fighter->story_time_remaining_frames > 60 && fade_alpha < 255)
            fade_alpha += 15;
        group_60[4]->set_color((static_cast<unsigned>(fade_alpha)<<24)|0x00ffffff);
        group_74[1]->set_color((static_cast<unsigned>(fade_alpha)<<24)|0x00ffffff);
        group_60[4]->enabled=true;
        group_74[1]->enabled=true;
        return;
    }
    if(fade_alpha){
        fade_alpha-=15;
        group_60[4]->set_color((static_cast<unsigned>(fade_alpha)<<24)|0x00ffffff);
        group_74[1]->set_color((static_cast<unsigned>(fade_alpha)<<24)|0x00ffffff);
        if(!fade_alpha){
            group_60[4]->enabled=false;
            group_74[1]->enabled=false;
        }
    }
}
}
