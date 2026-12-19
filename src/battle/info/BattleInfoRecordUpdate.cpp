#include "battle/collision/Collision.hpp"
#include "ui/design/DesignObjects.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "battle/info/InfoManagerResources.hpp"
#include "ui/design/UiPrimitives.hpp"
#include <deque>

namespace th105 {

static inline void release_effect(void *&effect)
{
    if (effect != 0) {
        --*reinterpret_cast<int *>(
            reinterpret_cast<unsigned char *>(effect) + 0x158);
        effect = 0;
    }
}

// Pointer-only view: the native HUD update consumes the 0x534 dword as a
// signed count. It is not constructed or embedded here.
struct FighterGaugeCountView {
    unsigned char prefix_000[0x534];
    int count_534;
};
typedef char FighterGaugeCount_offset[offsetof(FighterGaugeCountView, count_534) == 0x534 ? 1 : -1];
typedef char NativeSequence_size[sizeof(std::deque<FighterSequenceSlot>) == sizeof(FighterSequenceController) ? 1 : -1];
void PlayerInfoPanel::update_runtime()
{
    Character *fighter = fighter_18;
    const signed char direction = fighter->player_index == 0 ? 1 : -1;

    const int upper_target = fighter->attack_state.health;
    if (gauge < upper_target) {
        int value = gauge + fighter->attack_state.max_health / 120;
        if (value >= upper_target)
            value = upper_target;
        gauge = value;
    } else {
        gauge = upper_target;
    }

    const int lower_target = fighter->health_bar_target;
    if (gauge_10 > lower_target) {
        gauge_10 = gauge_10 - fighter->attack_state.max_health / 120 > lower_target
            ? gauge_10 - fighter->attack_state.max_health / 120 : lower_target;
    } else {
        gauge_10 = lower_target;
    }

    if (fighter->terminal_delay > 0)
        tail_ec->enabled = true;
    else if (tail_ec != 0)
        tail_ec->enabled = false;

    if (fighter_18->terminal_delay > 1)
        tail_f0->enabled = true;
    else if (tail_f0 != 0)
        tail_f0->enabled = false;

    if (fighter_18->terminal_delay > 2)
        tail_f4->enabled = true;
    else if (tail_f4 != 0)
        tail_f4->enabled = false;

#define UPDATE_GAUGE_ROW(I, UPPER, LOWER)                                    \
    group_24[I]->enabled = fighter_18->spirit < (UPPER);                \
    group_4c[I]->enabled = !group_24[I]->enabled;                            \
    group_60[I]->enabled = fighter_18->max_spirit > (LOWER);                \
    group_74[I]->enabled = !group_60[I]->enabled;                            \
    group_38[I]->enabled = fighter_18->max_spirit == (LOWER)

    UPDATE_GAUGE_ROW(0, 200, 0);
    UPDATE_GAUGE_ROW(1, 400, 200);
    UPDATE_GAUGE_ROW(2, 600, 400);
    UPDATE_GAUGE_ROW(3, 800, 600);
    UPDATE_GAUGE_ROW(4, 1000, 800);
#undef UPDATE_GAUGE_ROW

    Character *status_fighter = fighter_18;
    const int state_index = status_fighter->hand_count;
    const int total = state_index +
        reinterpret_cast<FighterGaugeCountView *>(status_fighter)->count_534;

    if (status_fighter->unknown_4e7 != 0) {
#define RESET_ACTIVE_ROW(I)                                                  \
        group_9c[I]->enabled = true;                                         \
        group_b0[I]->enabled = true;                                         \
        group_c4[I]->enabled = false;                                        \
        release_effect(owned_effect[I])
        RESET_ACTIVE_ROW(0);
        RESET_ACTIVE_ROW(1);
        RESET_ACTIVE_ROW(2);
        RESET_ACTIVE_ROW(3);
        RESET_ACTIVE_ROW(4);
#undef RESET_ACTIVE_ROW
        return;
    }

#define UPDATE_CURRENT_ROW(I)                                                \
    group_88[I]->enabled = fighter_18->hand_count == (I) && total > (I)
    group_88[0]->enabled = state_index == 0 && total > 0;
    UPDATE_CURRENT_ROW(1);
    UPDATE_CURRENT_ROW(2);
    UPDATE_CURRENT_ROW(3);
    UPDATE_CURRENT_ROW(4);
#undef UPDATE_CURRENT_ROW

    int visible_count = 0;
    Character *const sequence_fighter = fighter_18;
    if (sequence_fighter->hand_count != 0) {
        typedef std::deque<FighterSequenceSlot> NativeSequenceDeque;
        const NativeSequenceDeque *sequence = reinterpret_cast<const NativeSequenceDeque *>(
            &sequence_fighter->hand);
        // Indexed iterator access retains the native offset-range validation.
        visible_count = (sequence->begin() + 0)->field_02;
        if (fighter_18->weather == 2 && visible_count > 1)
            --visible_count;
    }
    if (visible_count > total)
        visible_count = 15;

#define UPDATE_EFFECT_ROW(I)                                                 \
    group_9c[I]->enabled = false;                                            \
    group_b0[I]->enabled = visible_count > (I) && total > (I);               \
    group_c4[I]->enabled = visible_count <= (I) && total > (I);              \
    if (visible_count <= (I))                                                \
        release_effect(owned_effect[I])
    UPDATE_EFFECT_ROW(0);
    UPDATE_EFFECT_ROW(1);
    UPDATE_EFFECT_ROW(2);
    UPDATE_EFFECT_ROW(3);
    UPDATE_EFFECT_ROW(4);
#undef UPDATE_EFFECT_ROW

    if (visible_count > fighter_18->hand_count || visible_count <= 0) {
        release_effect(owned_effect[0]);
        release_effect(owned_effect[1]);
        release_effect(owned_effect[2]);
        release_effect(owned_effect[3]);
        release_effect(owned_effect[4]);
        return;
    }

    for (int i = 0; i < visible_count; ++i) {
        if (owned_effect[i] == 0) {
            const unsigned short effect_id = static_cast<unsigned short>(
                (i > 0) + 32);
            owned_effect[i] = effect_manager_14->spawn_effect(
                    effect_id,
                    group_88[i]->position_x,
                    group_88[i]->position_y,
                    direction,
                    1,
                    0);
        }
    }
}

} // namespace th105
