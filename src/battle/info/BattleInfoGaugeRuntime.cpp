#include "InfoManagerResources.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"

#include "characters/Character.hpp"
#include "ui/design/DesignObjects.hpp"

#include <new>

// Borrows a live HUD or fighter scalar and normalizes it without clipping.
template <typename T>
class TGageValue : public IGageValue {
public:
    TGageValue(T sample, float range_start, float range_end)
        : sample(sample), range_start(range_start), range_span(range_end - range_start)
    {
    }

    virtual float value();

    T sample;
    float range_start;
    float range_span;
};

template <typename T>
float TGageValue<T>::value()
{
    return (static_cast<float>(*sample) - range_start) / range_span;
}

template class TGageValue<int *>;
template class TGageValue<short *>;

typedef char TGageValueIntPtrSize[sizeof(TGageValue<int *>) == 0x10 ? 1 : -1];
typedef char TGageValueShortPtrSize[sizeof(TGageValue<short *>) == 0x10 ? 1 : -1];

namespace th105 {

static CGage *gauge_of(::CDesignObjectBase *object)
{
    return &static_cast<CDesignGage *>(object)->gauge;
}

static void release_value_source(CGage *gauge)
{
    if (gauge->value_source != 0)
        ::operator delete(gauge->value_source);
}

void PlayerInfoPanel::bind_fighter(Character *fighter)
{
    PlayerInfoPanel *record = this;
    record->fighter = fighter;
    record->shown_health = fighter->attack_state.health;
    record->shown_trail = fighter->health_bar_target;

    CGage *primary = gauge_of(record->health_bar);
    float primary_span = static_cast<float>(fighter->attack_state.max_health);
    release_value_source(primary);
    primary->value_source = new TGageValue<int *>(&record->shown_health, 0.0f, primary_span);

    CGage *secondary = gauge_of(record->trail_bar);
    float secondary_span = static_cast<float>(record->fighter->attack_state.max_health);
    release_value_source(secondary);
    secondary->value_source = new TGageValue<int *>(&record->shown_trail, 0.0f, secondary_span);

    for (int i = 0; i < 5; ++i) {
        double start = static_cast<double>(i) * SpiritPerOrb;
        float start_value = static_cast<float>(start);
        CGage *spirit = gauge_of(record->spirit_fill[i]);
        short *spirit_points = &record->fighter->spirit;
        release_value_source(spirit);
        spirit->value_source = new TGageValue<short *>(
            spirit_points, start_value, static_cast<float>(start + SpiritPerOrb));

        CGage *repair = gauge_of(record->spirit_repair_gauges[i]);
        short *repair_progress = &record->fighter->orb_repair_progress;
        release_value_source(repair);
        repair->value_source = new TGageValue<short *>(repair_progress, 0.0f, static_cast<float>(OrbRepairThreshold));
    }

    for (int i = 0; i < 5; ++i) {
        CGage *card = gauge_of(record->card_charge_gauges[i]);
        short *card_charge = &record->fighter->card_gauge;
        release_value_source(card);
        card->value_source = new TGageValue<short *>(card_charge, 0.0f, static_cast<float>(CardChargePerDraw));
        if (record->card_ready_glows[i] != 0) {
            record->card_ready_glows[i]->retire();
            record->card_ready_glows[i] = 0;
        }
    }

    if (record->round_mark_1 != 0)
        record->round_mark_1->enabled = false;
    if (record->round_mark_2 != 0)
        record->round_mark_2->enabled = false;
    if (record->round_mark_3 != 0)
        record->round_mark_3->enabled = false;
}

void StoryOpponentPanel::bind_gauge_values()
{
    StoryOpponentPanel *panel = this;
    Character *fighter = panel->opponent;
    panel->shown_health = fighter->attack_state.health;
    panel->shown_trail = fighter->health_bar_target;
    CGage *health = gauge_of(panel->health_bar);
    float health_span = static_cast<float>(fighter->attack_state.max_health);
    release_value_source(health);
    health->value_source = new TGageValue<int *>(&panel->shown_health, 0.0f, health_span);

    CGage *trail = gauge_of(panel->trail_bar);
    float trail_span = static_cast<float>(panel->opponent->attack_state.max_health);
    release_value_source(trail);
    trail->value_source = new TGageValue<int *>(&panel->shown_trail, 0.0f, trail_span);

    static_cast<CDesignNumber *>(panel->countdown_number)->number.bind_value(&panel->countdown_seconds);
    static_cast<CDesignNumber *>(panel->secondary_countdown_number)->number.bind_value(&panel->countdown_seconds);
}

} // namespace th105
