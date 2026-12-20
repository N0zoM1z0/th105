#include "battle/collision/Collision.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/info/InfoManager.hpp"
#include <deque>
#include "battle/animation/EffectSprite.hpp"
#include "SpellRuntime.hpp"

#include "config/ScoreData.hpp"

// The checked native subscript has its own out-of-line COMDAT.
extern template th105::FighterSequenceSlot &
    std::deque<th105::FighterSequenceSlot>::operator[](unsigned int);

namespace th105 {

extern "C" void __cdecl _invalid_parameter_noinfo(void);

static inline std::deque<FighterSequenceSlot> &sequence_queue(Character *fighter)
{
    return reinterpret_cast<std::deque<FighterSequenceSlot> &>(
        fighter->hand);
}

bool Character::is_front_sequence_entry_ready_55a(signed char index)
{
    if (hand_count <= index) {
        return false;
    }

    int required =
        sequence_queue(this)[index].field_02 -
        (weather == WEATHER_CLOUDY);
    required = required < 1
        ? 1
        : sequence_queue(this)[index].field_02 -
              (weather == WEATHER_CLOUDY);
    return hand_count >= required;
}

void Character::advance_fighter_sequence_55c()
{
    if (sequence_queue(this).size() > 0) {
        std::deque<FighterSequenceSlot> &controller = sequence_queue(this);
        controller.front();
        controller.pop_front();
        hand_count = static_cast<signed char>(sequence_queue(this).size());
        if (hand_count == 0) {
            return;
        }

        int record_id = controller[0].record_id_00;
        SpellDeck *lookup = &spell_deck;
        const SpellCardRecord *record =
            lookup->find_local_then_common_spell_record(record_id);
        if (static_cast<unsigned char>(record->kind) ==
            static_cast<unsigned char>(SPELL_RECORD_MAX_HEALTH)) {
            record_id = controller[0].record_id_00;
            attack_state.max_health = lookup->find_local_then_common_spell_record(record_id)
                ->value_1e.value;
        }
    }
}

unsigned char Character::consume_spell_sequence_entry()
{
    if (fighter_category != 2) {
        return 0;
    }
    if (hand_count <= 0) {
        return 0;
    }

    g_info_manager->spell_banners[player_index].show_spell_card(
            static_cast<short>(
                sequence_queue(this)[0].record_id_00),
            0);

    if (statistic_enable_655 != 0 &&
        sequence_queue(this)[0].record_id_00 < 200) {
        get_score_data()->update_observed_record_statistics(
            attack_state.opponent->character_key_330,
            character_key_330,
            static_cast<short>(
                sequence_queue(this)[0].record_id_00),
            statistic_candidate);
    }

    advance_fighter_sequence_55c();
    if (hand_count > 0) {
        SpellCardRecord *record =
            spell_deck.find_local_then_common_spell_record(
                static_cast<short>(sequence_queue(this)[0].record_id_00));
        // A bound cost temporary delays the store past the next call's setup
        // and keeps the 16-bit load.
        const SpellRecordCopyShort &record_health = SpellRecordCopyShort(record->value_1e.value);
        attack_state.max_health = record_health;
        if (sequence_queue(this)[0].record_id_00 < 200) {
            const int id = sequence_queue(this)[0].record_id_00;
            post_advance_value =
                spell_deck.find_local_then_common_spell_record(id)->value_3c.value;
        } else {
            post_advance_value = -1;
        }
        statistic_candidate = -1;
        statistic_enable_655 = 0;
        return 1;
    }

    post_advance_value = -1;
    statistic_candidate = -1;
    statistic_enable_655 = 0;
    return 0;
}

extern unsigned g_spell_texture_load_state;
extern unsigned g_spell_texture_upload_state;

void Character::prepare_next_spell_sequence_entry()
{
    if (static_cast<signed char>(reinterpret_cast<std::deque<FighterSequenceSlot> *>(&hand)->size()) >= hand_size ||
        spell_deck.selection_ids.size() == 0)
        return;
    card_gauge=0;
    FighterSequenceSlot sequence_record;
    SpellDeck *lookup = &spell_deck;
    sequence_record.record_id_00=lookup->select_spell_record_id();
    SpellCardRecord *record=lookup->find_local_then_common_spell_record(sequence_record.record_id_00);
    if (!record)return;
    sequence_record.field_02=record->value_1e.value;
    if (record->kind == SPELL_RECORD_SKILL_CARD)
        sequence_record.field_02 = 1;
    if(record->card_texture_handle)
        sequence_record.sprite_04.set_texture(
            record->card_texture_handle,0,0,
            g_spell_texture_load_state,g_spell_texture_upload_state);
    reinterpret_cast<std::deque<FighterSequenceSlot> *>(
        &hand)->push_back(sequence_record);
    hand_count=static_cast<signed char>(reinterpret_cast<std::deque<FighterSequenceSlot> *>(&hand)->size());
}

} // namespace th105
