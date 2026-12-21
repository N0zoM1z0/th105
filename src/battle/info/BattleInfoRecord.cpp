#include "InfoManagerResources.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "ui/design/DesignObjects.hpp"
#include "battle/collision/Collision.hpp"
#include "../../ui/design/DesignBaseLifetime.hpp"
#include "../../ui/design/UiPrimitives.hpp"

namespace th105 {

extern "C" int __cdecl _ftol2_sse(double value);

static __forceinline void set_enabled(::CDesignObjectBase *object)
{
    object->enabled = true;
}

typedef char HandSlotGaugeWidthOffset[
    offsetof(CDesignGage, gauge) + offsetof(CSpriteBase, texture_width_78) == 0x90 ? 1 : -1];

static __forceinline float hand_slot_texture_width(::CDesignObjectBase *object)
{
    return static_cast<CDesignGage *>(object)->gauge.texture_width_78;
}

void PlayerInfoPanel::initialize(
    int index,
    CDesignBase *upper_design,
    CDesignBase *lower_design,
    InfoEffectManager *effect_manager)
{
    side = static_cast<signed char>(index);
    effects = effect_manager;

    upper_design->bind_object_alt(&health_bar, side + 10);
    upper_design->bind_object_alt(&trail_bar, side + 15);
    set_enabled(health_bar);
    set_enabled(trail_bar);

    upper_design->bind_object_alt(&round_mark_1, 5 * (side + 4));
    upper_design->bind_object_alt(&round_mark_2, 5 * side + 21);
    upper_design->bind_object_alt(&round_mark_3, 5 * side + 22);

    for (int i = 0; i < 5; ++i) {
        lower_design->bind_object_alt(&spirit_fill[i], i + 10 * (side + 2));
        set_enabled(spirit_fill[i]);
        lower_design->bind_object_alt(&spirit_full[i], i + 10 * (side + 4));
        lower_design->bind_object_alt(&spirit_slot[i], i + 10 * (side + 6));
        set_enabled(spirit_slot[i]);
        lower_design->bind_object_alt(&spirit_broken[i], i + 10 * (side + 8));
        lower_design->bind_object_alt(&spirit_repair_gauges[i], i + 10 * (side + 10));
    }

    for (int i = 0; i < 5; ++i) {
        lower_design->bind_object_alt(&card_charge_gauges[i], i + 10 * (side + 12));
        lower_design->bind_object_alt(&hidden_hand_slots[i], i + 10 * (side + 14));
        lower_design->bind_object_alt(&card_cost_markers[i], i + 10 * (side + 20));
        lower_design->bind_object_alt(&card_remainder_markers[i], i + 10 * side + 205);
        set_enabled(card_cost_markers[i]);
        if (card_ready_glows[i] != 0) {
            card_ready_glows[i]->retire();
            card_ready_glows[i] = 0;
        }
    }

    first_card_width = static_cast<float>(
        static_cast<int>(hand_slot_texture_width(card_charge_gauges[0])));
    card_scale = static_cast<float>(
        static_cast<int>(hand_slot_texture_width(card_charge_gauges[1]))) / first_card_width;
}

// Object IDs in data/battle/battleUpperStory.dat.
enum StoryUpperControlId {
    StoryUpperHealth = 11,
    StoryUpperTrailingHealth = 16,
    StoryUpperCountdownNumber = 110,
    StoryUpperSecondaryCountdownNumber = 111,
    StoryUpperCountdownCompanion = 120,
    StoryUpperControl121 = 121
};

void StoryOpponentPanel::initialize_story(
    CDesignBase *upper_design,
    CDesignBase *,
    InfoEffectManager *effect_manager)
{
    effects = effect_manager;
    upper_design->bind_object_alt(&health_bar, StoryUpperHealth);
    upper_design->bind_object_alt(&trail_bar, StoryUpperTrailingHealth);
    set_enabled(health_bar);
    set_enabled(trail_bar);
    upper_design->bind_object_alt(&countdown_number, StoryUpperCountdownNumber);
    upper_design->bind_object_alt(&secondary_countdown_number, StoryUpperSecondaryCountdownNumber);
    upper_design->bind_object_alt(&countdown_companion, StoryUpperCountdownCompanion);
    upper_design->bind_object_alt(&control_121, StoryUpperControl121);
}

void StoryOpponentPanel::attach_story_fighter(Character *fighter)
{
    opponent = fighter;
    bind_gauge_values();
    countdown_seconds = 0.0f;
    countdown_alpha = 0;
    countdown_number->enabled = false;
    countdown_companion->enabled = false;
}

} // namespace th105
