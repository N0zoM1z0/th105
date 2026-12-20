#include "battle/collision/Collision.hpp"
#include "battle/WeatherIds.hpp"
#include "ui/design/DesignObjects.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "battle/info/InfoManagerResources.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "ui/design/UiPrimitives.hpp"
#include <deque>

namespace th105 {

static inline void release_effect(InfoEffectObject *&effect)
{
    if (effect != 0) {
        effect->retire();
        effect = 0;
    }
}

typedef char NativeSequence_size[sizeof(std::deque<FighterSequenceSlot>) == sizeof(FighterSequenceController) ? 1 : -1];
void PlayerInfoPanel::update_runtime()
{
    Character *player = fighter;
    const signed char direction = player->player_index == 0 ? 1 : -1;

    const int upper_target = player->attack_state.health;
    if (shown_health < upper_target) {
        int value = shown_health + player->attack_state.max_health / 120;
        if (value >= upper_target)
            value = upper_target;
        shown_health = value;
    } else {
        shown_health = upper_target;
    }

    const int lower_target = player->health_bar_target;
    if (shown_trail > lower_target) {
        shown_trail = shown_trail - player->attack_state.max_health / 120 > lower_target
            ? shown_trail - player->attack_state.max_health / 120 : lower_target;
    } else {
        shown_trail = lower_target;
    }

    if (player->round_marks > 0)
        round_mark_1->enabled = true;
    else if (round_mark_1 != 0)
        round_mark_1->enabled = false;

    if (fighter->round_marks > 1)
        round_mark_2->enabled = true;
    else if (round_mark_2 != 0)
        round_mark_2->enabled = false;

    if (fighter->round_marks > 2)
        round_mark_3->enabled = true;
    else if (round_mark_3 != 0)
        round_mark_3->enabled = false;

#define UPDATE_GAUGE_ROW(I, UPPER, LOWER)                                    \
    spirit_fill[I]->enabled = fighter->spirit < (UPPER);                \
    spirit_full[I]->enabled = !spirit_fill[I]->enabled;                            \
    spirit_slot[I]->enabled = fighter->max_spirit > (LOWER);                \
    spirit_broken[I]->enabled = !spirit_slot[I]->enabled;                            \
    spirit_repair[I]->enabled = fighter->max_spirit == (LOWER)

    UPDATE_GAUGE_ROW(0, 200, 0);
    UPDATE_GAUGE_ROW(1, 400, 200);
    UPDATE_GAUGE_ROW(2, 600, 400);
    UPDATE_GAUGE_ROW(3, 800, 600);
    UPDATE_GAUGE_ROW(4, 1000, 800);
#undef UPDATE_GAUGE_ROW

    Character *status_fighter = fighter;
    const int state_index = status_fighter->hand_count;
    const int total = state_index +
        static_cast<int>(status_fighter->spell_deck.selection_ids.size());

    if (status_fighter->unknown_4e7 != 0) {
#define RESET_ACTIVE_ROW(I)                                                  \
        group_9c[I]->enabled = true;                                         \
        card_cost[I]->enabled = true;                                         \
        card_held[I]->enabled = false;                                        \
        release_effect(ready_glow[I])
        RESET_ACTIVE_ROW(0);
        RESET_ACTIVE_ROW(1);
        RESET_ACTIVE_ROW(2);
        RESET_ACTIVE_ROW(3);
        RESET_ACTIVE_ROW(4);
#undef RESET_ACTIVE_ROW
        return;
    }

#define UPDATE_CURRENT_ROW(I)                                                \
    card_fill[I]->enabled = fighter->hand_count == (I) && total > (I)
    card_fill[0]->enabled = state_index == 0 && total > 0;
    UPDATE_CURRENT_ROW(1);
    UPDATE_CURRENT_ROW(2);
    UPDATE_CURRENT_ROW(3);
    UPDATE_CURRENT_ROW(4);
#undef UPDATE_CURRENT_ROW

    int visible_count = 0;
    Character *const sequence_fighter = fighter;
    if (sequence_fighter->hand_count != 0) {
        typedef std::deque<FighterSequenceSlot> NativeSequenceDeque;
        const NativeSequenceDeque *sequence = reinterpret_cast<const NativeSequenceDeque *>(
            &sequence_fighter->hand);
        // Indexed iterator access retains the native offset-range validation.
        visible_count = (sequence->begin() + 0)->field_02;
        if (fighter->weather == WEATHER_CLOUDY && visible_count > 1)
            --visible_count;
    }
    if (visible_count > total)
        visible_count = 15;

#define UPDATE_EFFECT_ROW(I)                                                 \
    group_9c[I]->enabled = false;                                            \
    card_cost[I]->enabled = visible_count > (I) && total > (I);               \
    card_held[I]->enabled = visible_count <= (I) && total > (I);              \
    if (visible_count <= (I))                                                \
        release_effect(ready_glow[I])
    UPDATE_EFFECT_ROW(0);
    UPDATE_EFFECT_ROW(1);
    UPDATE_EFFECT_ROW(2);
    UPDATE_EFFECT_ROW(3);
    UPDATE_EFFECT_ROW(4);
#undef UPDATE_EFFECT_ROW

    if (visible_count > fighter->hand_count || visible_count <= 0) {
        release_effect(ready_glow[0]);
        release_effect(ready_glow[1]);
        release_effect(ready_glow[2]);
        release_effect(ready_glow[3]);
        release_effect(ready_glow[4]);
        return;
    }

    for (int i = 0; i < visible_count; ++i) {
        if (ready_glow[i] == 0) {
            const unsigned short effect_id = static_cast<unsigned short>(
                (i > 0) + 32);
            ready_glow[i] = effects->spawn_effect(
                    effect_id,
                    card_fill[i]->position_x,
                    card_fill[i]->position_y,
                    direction,
                    1,
                    0);
        }
    }
}

} // namespace th105
