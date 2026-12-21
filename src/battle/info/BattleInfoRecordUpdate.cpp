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

    Character *panel_fighter = fighter;
    const int held_cards = panel_fighter->hand_count;
    const int total_cards_left = held_cards +
        static_cast<int>(panel_fighter->spell_deck.selection_ids.size());

    if (panel_fighter->hide_card_hand != 0) {
#define HIDE_HAND_SLOT(I)                                                 \
        hidden_hand_slots[I]->enabled = true;                             \
        card_cost_markers[I]->enabled = true;                             \
        card_remainder_markers[I]->enabled = false;                       \
        release_effect(card_ready_glows[I])
        HIDE_HAND_SLOT(0);
        HIDE_HAND_SLOT(1);
        HIDE_HAND_SLOT(2);
        HIDE_HAND_SLOT(3);
        HIDE_HAND_SLOT(4);
#undef HIDE_HAND_SLOT
        return;
    }

#define UPDATE_CARD_CHARGE_SLOT(I)                                        \
    card_charge_gauges[I]->enabled = fighter->hand_count == (I) && total_cards_left > (I)
    card_charge_gauges[0]->enabled = held_cards == 0 && total_cards_left > 0;
    UPDATE_CARD_CHARGE_SLOT(1);
    UPDATE_CARD_CHARGE_SLOT(2);
    UPDATE_CARD_CHARGE_SLOT(3);
    UPDATE_CARD_CHARGE_SLOT(4);
#undef UPDATE_CARD_CHARGE_SLOT

    int cost_cutoff = 0;
    const Character *const hand_owner = fighter;
    if (hand_owner->hand_count != 0) {
        // Indexed iterator access retains the native offset-range validation.
        cost_cutoff = (hand_owner->hand.begin() + 0)->card_cost;
        if (fighter->weather == WEATHER_CLOUDY && cost_cutoff > 1)
            --cost_cutoff;
    }
    // If the deck cannot cover the cost, put every remaining slot below the cutoff.
    if (cost_cutoff > total_cards_left)
        cost_cutoff = 15;

#define UPDATE_CARD_COST_MARKERS(I)                                                    \
    hidden_hand_slots[I]->enabled = false;                                             \
    card_cost_markers[I]->enabled = cost_cutoff > (I) && total_cards_left > (I);       \
    card_remainder_markers[I]->enabled = cost_cutoff <= (I) && total_cards_left > (I); \
    if (cost_cutoff <= (I))                                                            \
        release_effect(card_ready_glows[I])
    UPDATE_CARD_COST_MARKERS(0);
    UPDATE_CARD_COST_MARKERS(1);
    UPDATE_CARD_COST_MARKERS(2);
    UPDATE_CARD_COST_MARKERS(3);
    UPDATE_CARD_COST_MARKERS(4);
#undef UPDATE_CARD_COST_MARKERS

    if (cost_cutoff > fighter->hand_count || cost_cutoff <= 0) {
        release_effect(card_ready_glows[0]);
        release_effect(card_ready_glows[1]);
        release_effect(card_ready_glows[2]);
        release_effect(card_ready_glows[3]);
        release_effect(card_ready_glows[4]);
        return;
    }

    for (int i = 0; i < cost_cutoff; ++i) {
        if (card_ready_glows[i] == 0) {
            const unsigned short effect_id = static_cast<unsigned short>(
                (i > 0) + InfoEffectObject::FirstCardReadyGlow);
            card_ready_glows[i] = effects->spawn_effect(
                    effect_id,
                    card_charge_gauges[i]->position_x,
                    card_charge_gauges[i]->position_y,
                    direction,
                    1,
                    0);
        }
    }
}

} // namespace th105
