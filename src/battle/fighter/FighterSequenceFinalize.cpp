#include "battle/info/InfoManager.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"

#include "config/ScoreData.hpp"

namespace th105 {

void Character::set_story_card_banner(int hold_frames)
{
    if (hand_count == 0) {
        return;
    }

    if (hold_frames != 0) {
        if (story_time_limit_frames >= 0) {
            story_time_remaining_frames = story_time_limit_frames;
        }

        get_score_data()->record_story_card_attempt(
            attack_state.opponent->character_key_330,
            character_key_330,
            (&hand[0])->record_id);
        cut_in.start();
    }

    g_info_manager->spell_banners[player_index].show_spell_card(
            (&hand[0])->record_id,
            hold_frames);
}

} // namespace th105
