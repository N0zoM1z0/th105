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

static __forceinline float object_metric_90(::CDesignObjectBase *object)
{
    return *reinterpret_cast<float *>(
        reinterpret_cast<unsigned char *>(object) + 0x90);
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
        lower_design->bind_object_alt(&spirit_repair[i], i + 10 * (side + 10));
    }

    for (int i = 0; i < 5; ++i) {
        lower_design->bind_object_alt(&card_fill[i], i + 10 * (side + 12));
        lower_design->bind_object_alt(&group_9c[i], i + 10 * (side + 14));
        lower_design->bind_object_alt(&card_cost[i], i + 10 * (side + 20));
        lower_design->bind_object_alt(&card_held[i], i + 10 * side + 205);
        set_enabled(card_cost[i]);
        if (ready_glow[i] != 0) {
            ready_glow[i]->retire();
            ready_glow[i] = 0;
        }
    }

    first_card_width = static_cast<float>(
        static_cast<int>(object_metric_90(card_fill[0])));
    card_scale = static_cast<float>(
        static_cast<int>(object_metric_90(card_fill[1]))) / first_card_width;
}

void StoryInfoRecord80::initialize_story(
    CDesignBase *upper_design,
    CDesignBase *,
    InfoEffectManager *context)
{
    story_context = context;
    upper_design->bind_object_alt(&secondary_20, 11);
    upper_design->bind_object_alt(&group_24[0], 16);
    set_enabled(secondary_20);
    set_enabled(group_24[0]);
    upper_design->bind_object_alt(&group_60[4], 110);
    upper_design->bind_object_alt(&group_74[0], 111);
    upper_design->bind_object_alt(&group_74[1], 120);
    upper_design->bind_object_alt(&group_74[2], 121);
}

void StoryInfoRecord80::attach_story_fighter(Character *fighter)
{
    story_fighter = fighter;
    bind_story_values_471a80();
    story_time_remaining_seconds = 0.0f;
    fade_alpha = 0;
    group_60[4]->enabled = false;
    group_74[1]->enabled = false;
}

} // namespace th105
