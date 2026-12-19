#include "FighterSequenceEffect.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"

#include "config/ScoreData.hpp"

namespace th105 {

void Character::finalize_sequence_entry_45bb10(int outcome)
{
    if (hand_count == 0) {
        return;
    }

    if (outcome != 0) {
        if (post_advance_value >= 0) {
            statistic_candidate = post_advance_value;
        }

        get_score_data()->record_sequence_result(
            attack_state.opponent->character_key_330,
            character_key_330,
            (&hand[0])->record_id_00);
        reinterpret_cast<FighterSequenceEffectView *>(
            reinterpret_cast<unsigned char *>(this) + 0x3d0)
            ->reset_and_set_color();
    }

    g_info_manager->spell_banners[player_index].show_spell_card(
            (&hand[0])->record_id_00,
            outcome);
}

} // namespace th105
