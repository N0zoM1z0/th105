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
void StoryOpponentPanel::render(float) {}

void StoryOpponentPanel::update_story()
{
    Character *fighter = opponent;
    if (shown_health < fighter->attack_state.health) {
        shown_health = (shown_health + fighter->attack_state.max_health / 120 < fighter->attack_state.health)
            ? (shown_health + fighter->attack_state.max_health / 120) : fighter->attack_state.health;
    } else {
        shown_health = fighter->attack_state.health;
    }
    if (shown_trail > fighter->health_bar_target) {
        shown_trail = (shown_trail - fighter->attack_state.max_health / 120 > fighter->health_bar_target)
            ? (shown_trail - fighter->attack_state.max_health / 120) : fighter->health_bar_target;
    } else {
        shown_trail = fighter->health_bar_target;
    }

    if (fighter->story_time_remaining_frames >= 0) {
        countdown_seconds = static_cast<float>(fighter->story_time_remaining_frames / 60.0);
        if (fighter->story_time_limit_frames - fighter->story_time_remaining_frames > 60 && countdown_alpha < 255)
            countdown_alpha += 15;
        countdown_number->set_color((static_cast<unsigned>(countdown_alpha) << 24) | 0x00ffffff);
        countdown_companion->set_color((static_cast<unsigned>(countdown_alpha) << 24) | 0x00ffffff);
        countdown_number->enabled = true;
        countdown_companion->enabled = true;
        return;
    }
    if (countdown_alpha) {
        countdown_alpha -= 15;
        countdown_number->set_color((static_cast<unsigned>(countdown_alpha) << 24) | 0x00ffffff);
        countdown_companion->set_color((static_cast<unsigned>(countdown_alpha) << 24) | 0x00ffffff);
        if (!countdown_alpha) {
            countdown_number->enabled = false;
            countdown_companion->enabled = false;
        }
    }
}
}
