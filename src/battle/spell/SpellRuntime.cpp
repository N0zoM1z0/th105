#include "battle/spell/SpellRuntime.hpp"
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

bool Character::can_afford_hand_entry(signed char index)
{
    if (hand_count <= index) {
        return false;
    }

    int required =
        hand[index].card_cost -
        (weather == WEATHER_CLOUDY);
    required = required < 1
        ? 1
        : hand[index].card_cost -
              (weather == WEATHER_CLOUDY);
    return hand_count >= required;
}

void Character::discard_front_hand_entry()
{
    if (hand.size() > 0) {
        std::deque<FighterSequenceSlot> &controller = hand;
        controller.front();
        controller.pop_front();
        hand_count = static_cast<signed char>(hand.size());
        if (hand_count == 0) {
            return;
        }

        int record_id = controller[0].record_id;
        SpellDeck *lookup = &spell_deck;
        const SpellCardRecord *record =
            lookup->find_local_then_common_spell_record(record_id);
        if (static_cast<unsigned char>(record->kind) ==
            static_cast<unsigned char>(SPELL_RECORD_MAX_HEALTH)) {
            record_id = controller[0].record_id;
            attack_state.max_health = lookup->find_local_then_common_spell_record(record_id)
                ->kind_payload.value;
        }
    }
}

unsigned char Character::consume_spell_sequence_entry()
{
    if (fighter_category != FighterCategoryStoryOpponent) {
        return 0;
    }
    if (hand_count <= 0) {
        return 0;
    }

    g_info_manager->spell_banners[player_index].show_spell_card(
            static_cast<short>(
                hand[0].record_id),
            0);

    if (story_spell_result_eligible != 0 &&
        hand[0].record_id < FighterSpellCardFirst) {
        get_score_data()->record_story_card_clear(
            attack_state.opponent->character_key,
            character_key,
            static_cast<short>(
                hand[0].record_id),
            story_time_remaining_frames);
    }

    discard_front_hand_entry();
    if (hand_count > 0) {
        SpellCardRecord *record =
            spell_deck.find_local_then_common_spell_record(
                static_cast<short>(hand[0].record_id));
        // The bound health temporary delays the store past the next call's setup
        // and keeps the 16-bit load.
        const SpellRecordCopyShort &record_health = SpellRecordCopyShort(record->kind_payload.value);
        attack_state.max_health = record_health;
        if (hand[0].record_id < FighterSpellCardFirst) {
            const int id = hand[0].record_id;
            story_time_limit_frames =
                spell_deck.find_local_then_common_spell_record(id)->story_time_limit_frames.value;
        } else {
            story_time_limit_frames = -1;
        }
        story_time_remaining_frames = -1;
        story_spell_result_eligible = 0;
        return 1;
    }

    story_time_limit_frames = -1;
    story_time_remaining_frames = -1;
    story_spell_result_eligible = 0;
    return 0;
}

void Character::draw_card_into_hand()
{
    if (static_cast<signed char>(hand.size()) >= hand_capacity ||
        spell_deck.draw_queue.size() == 0)
        return;
    card_gauge = 0;
    FighterSequenceSlot sequence_record;
    SpellDeck *lookup = &spell_deck;
    sequence_record.record_id = lookup->draw_next_card_id();
    SpellCardRecord *record = lookup->find_local_then_common_spell_record(sequence_record.record_id);
    if (!record)
        return;
    sequence_record.card_cost = record->kind_payload.value;
    if (record->kind == SPELL_RECORD_SKILL_CARD)
        sequence_record.card_cost = 1;
    if (record->card_texture_handle)
        sequence_record.card_sprite.set_texture(
            record->card_texture_handle, 0, 0,
            g_spell_card_image_width, g_spell_card_image_height);
    hand.push_back(sequence_record);
    hand_count = static_cast<signed char>(hand.size());
}

} // namespace th105
