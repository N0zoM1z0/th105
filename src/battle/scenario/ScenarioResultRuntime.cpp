#include "ScenarioData.hpp"
#include "battle/CardRewards.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

int __cdecl selector_random_roll(int limit);
void draw_profile_overlay(unsigned char alpha);

void ScenarioResultResource::hide_and_reset()
{
    ::CDesignObjectBase *object = panels[1];
    rank_icon_argb[0] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    object = panels[2];
    rank_icon_argb[1] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    object = panels[3];
    rank_icon_argb[2] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    phase = FadeIn;
    phase_frame = 0;
    presentation_alpha = 0;
    active = 0;
}

void ScenarioResultResource::apply_rank_deltas(
    int damage_delta, int time_delta, int spell_delta)
{
    rank_levels[DamageRank] = damage_delta + rank_levels[DamageRank] < 0
        ? 0 : damage_delta + rank_levels[DamageRank];
    rank_levels[TimeRank] = time_delta + rank_levels[TimeRank] < 0
        ? 0 : time_delta + rank_levels[TimeRank];
    rank_levels[SpellRank] = spell_delta + rank_levels[SpellRank] < 0
        ? 0 : spell_delta + rank_levels[SpellRank];
}

void ScenarioResultResource::begin_dismissal()
{
    if (active != 0 && phase == AwaitAdvance) {
        phase = FadeOut;
        phase_frame = 0;
        int *rank = &rank_levels[0];
        int remaining = RankCount;
        do {
            if (selector_random_roll(3) < *rank)
                ++g_card_reward_rolls;
            ++rank;
        } while (--remaining != 0);
    }
}

void ScenarioResultResource::reset()
{
    rank_levels[0] = InitialRankLevel;
    rank_levels[1] = InitialRankLevel;
    rank_levels[2] = InitialRankLevel;

    ::CDesignObjectBase *object = panels[1];
    rank_icon_argb[0] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    object = panels[2];
    rank_icon_argb[1] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    object = panels[3];
    rank_icon_argb[2] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    phase = FadeIn;
    phase_frame = 0;
    presentation_alpha = 0;
    active = 0;
}

void ScenarioResultResource::update_rank_icon(int index, int reveal_frame)
{
    if (reveal_frame > 15)
        reveal_frame = 15;
    else if (reveal_frame < 0)
        return;

    if (rank_levels[index] != 0) {
        rank_icon_argb[index] = 0xffffffffu;
        rank_icon_scale[index] = static_cast<float>(
            static_cast<double>(15 - reveal_frame) / 7.5 + 1.0);
    } else {
        rank_icon_scale[index] = 1.0f;
        rank_icon_argb[index] =
            (static_cast<unsigned>(255 * reveal_frame / 15) << 24) | 0x00ffffffu;
    }
}

void ScenarioResultResource::render()
{
    if (active == 0)
        return;
    if (presentation_alpha != 0)
        draw_profile_overlay(presentation_alpha);
    panels[0]->set_color(
        (static_cast<unsigned>(presentation_alpha) << 24) | 0x00ffffffu);
    result_design.render();

    CTile *tile = &rank_icon;
    for (unsigned int index = 0; index < RankCount; ++index) {
        tile->set_color(rank_icon_argb[index]);
        const float current_scale = rank_icon_scale[index];
        tile->scale_x = current_scale;
        tile->scale_y = current_scale;

        ::CDesignObjectBase *anchor = rank_anchors[index];
        ::CDesignObjectBase *panel = panels[index + 1];
        const int rank_column = rank_levels[index];
        tile->render(
            panel->origin_x + anchor->position_x,
            anchor->position_y,
            rank_column,
            0);
    }
}

} // namespace th105
