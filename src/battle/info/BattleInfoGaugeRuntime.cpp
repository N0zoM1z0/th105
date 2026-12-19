#include "InfoManagerResources.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"

#include "characters/Character.hpp"
#include "ui/design/DesignObjects.hpp"

#include <new>

// Reads a fighter value through a pointer and maps [start, end] to [0, 1].
template <typename T>
class TGageValue : public IGageValue {
public:
    TGageValue(T target, float start, float end)
        : target(target), start(start), span(end - start)
    {
    }

    virtual float value();

    T target;
    float start;
    float span;
};

template <typename T>
float TGageValue<T>::value()
{
    return (static_cast<float>(*target) - start) / span;
}

template class TGageValue<int *>;
template class TGageValue<short *>;

typedef char TGageValueIntPtrSize[sizeof(TGageValue<int *>) == 0x10 ? 1 : -1];
typedef char TGageValueShortPtrSize[sizeof(TGageValue<short *>) == 0x10 ? 1 : -1];

namespace th105 {

static CGage *gauge_of(::CDesignObjectBase *object)
{
    return &static_cast<CDesignGage *>(object)->gage_18;
}

static void release_value(CGage *gauge)
{
    if (gauge->value_a0 != 0)
        ::operator delete(gauge->value_a0);
}

void PlayerInfoPanel::bind_fighter(Character *fighter)
{
    PlayerInfoPanel *record = this;
    record->fighter_18 = fighter;
    record->gauge = fighter->attack_state.health;
    record->gauge_10 = fighter->health_bar_target;

    CGage *primary = gauge_of(record->primary_1c);
    float primary_span = static_cast<float>(fighter->attack_state.max_health);
    release_value(primary);
    primary->value_a0 = new TGageValue<int *>(&record->gauge, 0.0f, primary_span);

    CGage *secondary = gauge_of(record->secondary_20);
    float secondary_span = static_cast<float>(record->fighter_18->attack_state.max_health);
    release_value(secondary);
    secondary->value_a0 = new TGageValue<int *>(&record->gauge_10, 0.0f, secondary_span);

    for (int i = 0; i < 5; ++i) {
        double start = static_cast<double>(i) * 200.0;
        float start_value = static_cast<float>(start);
        CGage *group24 = gauge_of(record->group_24[i]);
        short *value24 = &record->fighter_18->spirit;
        release_value(group24);
        group24->value_a0 = new TGageValue<short *>(
            value24, start_value, static_cast<float>(start + 200.0));

        CGage *group38 = gauge_of(record->group_38[i]);
        short *value38 = &record->fighter_18->orb_repair;
        release_value(group38);
        group38->value_a0 = new TGageValue<short *>(value38, 0.0f, 4800.0f);
    }

    for (int i = 0; i < 5; ++i) {
        CGage *group88 = gauge_of(record->group_88[i]);
        short *value88 = &record->fighter_18->card_gauge;
        release_value(group88);
        group88->value_a0 = new TGageValue<short *>(value88, 0.0f, 500.0f);
        if (record->owned_effect[i] != 0) {
            record->owned_effect[i]->retire();
            record->owned_effect[i] = 0;
        }
    }

    if (record->tail_ec != 0)
        record->tail_ec->enabled = false;
    if (record->tail_f0 != 0)
        record->tail_f0->enabled = false;
    if (record->tail_f4 != 0)
        record->tail_f4->enabled = false;
}

void StoryInfoRecord80::bind_story_values_471a80()
{
    StoryInfoRecord80 *record = this;
    Character *fighter = record->story_fighter;
    record->story_health = fighter->attack_state.health;
    record->gauge = fighter->health_bar_target;
    CGage *primary = gauge_of(record->secondary_20);
    float primary_span = static_cast<float>(fighter->attack_state.max_health);
    release_value(primary);
    primary->value_a0 = new TGageValue<int *>(&record->story_health, 0.0f, primary_span);

    CGage *secondary = gauge_of(record->group_24[0]);
    float secondary_span = static_cast<float>(record->story_fighter->attack_state.max_health);
    release_value(secondary);
    secondary->value_a0 = new TGageValue<int *>(&record->gauge, 0.0f, secondary_span);

    static_cast<CDesignNumber *>(record->group_60[4])->number_18.bind_value(&record->story_progress);
    static_cast<CDesignNumber *>(record->group_74[0])->number_18.bind_value(&record->story_progress);
}

} // namespace th105
