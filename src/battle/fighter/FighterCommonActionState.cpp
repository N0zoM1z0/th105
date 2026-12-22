#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include <deque>
#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "battle/PairEmbeddedMode.hpp"
#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"

namespace th105 {

int __cdecl selector_random_roll(int limit);
extern int g_weather;
extern int g_weather_forecast;
extern short g_weather_timer;

// Target4399C0 is the checked VC8 deque member (94 canonical bytes).
typedef std::deque<FighterSequenceSlot> CommonNativeSequenceDeque;
typedef char CommonNativeSequenceDeque_size[(sizeof(CommonNativeSequenceDeque)==0x14)?1:-1];


float __fastcall stage_surface_height_at_x(::AnimationObject *object);

void CharacterEx::update_common_action_state()
{
  short repair_before;
  short spirit_capacity;
  float slowed_velocity_x;
  const int action = current_action;
  switch (action) {
      // The switch exit keeps this clamp ahead of the later copies.
      case FighterStandingHitFirst:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0) {
          if ((velocity_x = (velocity_x + 3.0)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;

      case FighterStandingHitFirst + 1:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0) {
          const float adjusted = (velocity_x + 3.0);
          velocity_x = adjusted;
          if (adjusted > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;

      case FighterStandingHitFirst + 2:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0) {
          float adjusted;
          adjusted = (velocity_x + 3.0);
          velocity_x = adjusted;
          if (adjusted > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;

      case FighterStandingHitFirst + 3:
      case FighterAlternateStandingHitFirst + 3:
      case FighterCrouchingHitFirst + 3:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0 && work_short_1 == 0) {
          if ((velocity_x = (velocity_x + 1.5)) > 0.0)
            velocity_x = 0.0f;
        }
        if (velocity_x > 0.0 && work_short_1 == 1) {
          if ((velocity_x = (velocity_x - 0.75)) < 0.0)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && velocity_x < -8.0f) {
          velocity_x = -velocity_x;
          work_short_1 = 1;
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(SystemSoundImpact);
        }
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;

      case FighterStandingHitFirst + 4:
      case FighterAlternateStandingHitFirst + 4:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        return;

      case FighterStandingHitFirst + 5:
      case FighterAlternateStandingHitFirst + 5:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
          if ((velocity_x = (velocity_x - 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;

      case FighterAlternateStandingHitFirst:
      case FighterAlternateStandingHitFirst + 1:
      case FighterAlternateStandingHitFirst + 2:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = (velocity_x + 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;

      case FighterCrouchingHitFirst:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = (velocity_x + 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        break;

      case FighterCrouchingHitFirst + 1:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = (velocity_x + 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        break;

      case FighterCrouchingHitFirst + 2:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = (velocity_x + 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        break;

      case FighterCrouchingHitFirst + 4:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        break;

      case FighterCrouchingHitFirst + 5:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
          if ((velocity_x = (velocity_x - 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        break;

      case FighterAirHit: {
        const short direction = work_short_0;
        if (direction > 0) {
          if (velocity_x > 2.0f)
            velocity_x = (velocity_x - 0.5);
          if (velocity_x < 2.0f)
            velocity_x = 2.0f;
        }
        if (direction < 0) {
          if (velocity_x < -2.0f)
            velocity_x = (velocity_x + 0.5);
          if (velocity_x > -2.0f)
            velocity_x = -2.0f;
        }
        velocity_y -= acceleration_y;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
          if ((velocity_x = (velocity_x + 1.0)) > 0.0f)
            velocity_x = 0.0f;
          if (contact_was_nonprojectile)
            outgoing_push_x = velocity_x;
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          zero_velocity_acceleration();
          position_y = 0.0f;
          set_action(FighterLand);
          return;
        }
        if (advance_frame_and_dispatch())
          set_action(FighterFall);
        return;
      }

      case FighterAirHitLaunched:
        // The switch exit keeps this landing sequence as the shared copy.
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        velocity_y = velocity_y - acceleration_y;
        if (velocity_y > 0.0)
          velocity_y = velocity_y - acceleration_y;
        if ((unsigned char)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(FighterGroundImpact);
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(SystemSoundImpact);
          break;
        }
        if (work_short_0 > 0)
          --work_short_0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0) {
          if ((velocity_x = (velocity_x + 1.0)) > 0.0f)
            velocity_x = 0.0f;
          if (contact_was_nonprojectile)
            outgoing_push_x = (work_short_0 * -2.0);
        }
        advance_frame_and_dispatch();
        return;

      case FighterAirHitHeavyFall:
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        velocity_y -= acceleration_y;
        if ((unsigned char)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(FighterGroundImpact);
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(SystemSoundImpact);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x < 0.0) {
          if ((velocity_x = (velocity_x + 1.0)) > 0.0f)
            velocity_x = 0.0f;
          if (contact_was_nonprojectile)
            outgoing_push_x = velocity_x;
        }
        advance_frame_and_dispatch();
        return;

      case FighterAirHitBlownBack:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(FighterGroundImpact);
          publish_battle_layout_scalar(5.0f);
          dispatch_indexed_event_member(SystemSoundImpact);
          break;
        }
        advance_frame_and_dispatch();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1 && velocity_y != 0.0f) {
          if (velocity_x == 0.0f)
            select_sequence(3);
          else
            select_sequence(2);
          break;
        }
        if (--work_short_0 < 0)
          work_short_0 = 0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0) {
          if ((velocity_x = (velocity_x + 2.5)) > 0.0f)
            velocity_x = 0.0f;
          if (contact_was_nonprojectile)
            outgoing_push_x = (work_short_0 * -2.0);
        }
        return;

      case FighterAirHitLaunchedWallBounce:
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
          set_action(FighterWallSlam);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
          set_action(FighterWallBounce);
          break;
        }
        velocity_y -= acceleration_y;
        if ((unsigned char)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(FighterGroundImpact);
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(SystemSoundImpact);
        } else {
          advance_frame_and_dispatch();
        }
        break;

      case FighterAirHitBlownBackWallBounce:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(FighterGroundImpact);
          publish_battle_layout_scalar(5.0f);
          dispatch_indexed_event_member(SystemSoundImpact);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
          set_action(FighterWallSlam);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
          set_action(FighterWallBounce);
          break;
        }
        advance_frame_and_dispatch();
        if (sequence_time) {
finish_common_action:
          return;
        }
        if (frame_timer)
          return;
        if (frame_index)
          return;
        if (sequence_index != 1)
          return;
        if (velocity_y == 0.0f)
          return;
        if (velocity_x == 0.0f)
          select_sequence(3);
        else
          select_sequence(2);
        break;

      case FighterWallSlam:
        if (sequence_index > 0)
          rotation_z -= 30.0f;
        velocity_y -= acceleration_y;
        if ((unsigned char)has_crossed_stage_surface_while_descending()) {
          dispatch_indexed_event_member(SystemSoundImpact);
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(FighterGroundImpact);
          rotation_z = 0.0f;
          publish_battle_layout_scalar(2.0f);
          reset_transform();
          return;
        }
        advance_frame_and_dispatch();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
          velocity_x = -3.0f;
          velocity_y = 10.0f;
          acceleration_y = 0.5f;
          facing = -facing;
        }
        break;

      case FighterAirHitSpinning:
        rotation_z -= 30.0f;
        velocity_y -= acceleration_y;
        if ((unsigned char)has_crossed_stage_surface_while_descending()) {
          dispatch_indexed_event_member(SystemSoundImpact);
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(FighterGroundImpact);
          rotation_z = 0.0f;
          publish_battle_layout_scalar(2.0f);
          reset_transform();
          return;
        }
        advance_frame_and_dispatch();
        return;

      case FighterWallBounce:
        velocity_y -= acceleration_y;
        if ((unsigned char)has_crossed_stage_surface_while_descending()) {
          dispatch_indexed_event_member(SystemSoundImpact);
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(FighterGroundImpact);
          publish_battle_layout_scalar(2.0f);
          return;
        }
        advance_frame_and_dispatch();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
          velocity_x = -5.0f;
          velocity_y = 3.0f;
          acceleration_y = 0.5f;
          facing = -facing;
        }
        break;

      case FighterAirHitBlownBackGroundBounce:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(FighterGroundBounce);
          publish_battle_layout_scalar(5.0f);
          dispatch_indexed_event_member(SystemSoundImpact);
          break;
        }
        advance_frame_and_dispatch();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1 && velocity_y != 0.0f) {
          if (velocity_x == 0.0f)
            select_sequence(3);
          else
            select_sequence(2);
          break;
        }
        if (--work_short_0 < 0)
          work_short_0 = 0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0) {
          if ((velocity_x = (velocity_x + 2.5)) > 0.0f)
            velocity_x = 0.0f;
          if (contact_was_nonprojectile)
            outgoing_push_x = (work_short_0 * -2.0);
        }
        return;
      case FighterGroundBounce:
        if ( sequence_index > 0
          && (rotation_z = rotation_z - 40.0,
              velocity_y = velocity_y - acceleration_y,
              (unsigned char)has_crossed_stage_surface_while_descending()) )
        {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();position_y = 0.0;
          set_action(FighterGroundImpact);
          rotation_z = 0.0;
          publish_battle_layout_scalar(2.0);
          reset_transform();
          dispatch_indexed_event_member(SystemSoundImpact);
        }
        else
        {
          advance_frame_and_dispatch();
          if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          {
            velocity_x = work_short_0 * 0.0025f;
            velocity_y = 0.0025f * -work_short_1;
            acceleration_y = 0.25;
            center_x = (float)default_center_x;
            center_y = (float)default_center_y;
          }
        }
        return;
      case FighterGroundImpact:
        // These input dwords use unsigned thresholds (JA/JBE), not signed
        // comparisons; retain that interpretation independently of storage.
        if ( sequence_index == 3 )
          resolve_stage_surface_landing_transition();
        if ( (input_horizontal * facing) > 0
          && (static_cast<unsigned>(input_a) > 0
            || static_cast<unsigned>(input_b) > 0
            || static_cast<unsigned>(input_c) > 0
            || static_cast<unsigned>(input_d) > 0) )
        {
          work_short_0 = 1;
        }
        if ( (input_horizontal * facing) < 0
          && (static_cast<unsigned>(input_a) > 0
            || static_cast<unsigned>(input_b) > 0
            || static_cast<unsigned>(input_c) > 0
            || static_cast<unsigned>(input_d) > 0) )
        {
          work_short_0 = 2;
        }
        if ( (sequence_index == 1 || sequence_index == 2)
          && (velocity_y = velocity_y - acceleration_y, (unsigned char)has_crossed_stage_surface_while_descending()) )
        {
          position_y = 0.0;
          zero_velocity_acceleration();
          select_sequence(3);
        }
        else
        {
          if (advance_frame_and_dispatch())
          {
            set_action(FighterKnockedDown);
            if ( defeat_state )
              set_action(FighterDefeated);
          }
          if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          {
            velocity_x = work_short_0 * 0.005f;
            velocity_y = 0.005f * -work_short_1;
            acceleration_y = 2.0;
          }
        }
        return;
      case FighterKnockedDown:
        resolve_stage_surface_landing_transition();
        if ( (input_horizontal * facing) > 0
          && (static_cast<unsigned>(input_a) > 0
            || static_cast<unsigned>(input_b) > 0
            || static_cast<unsigned>(input_c) > 0
            || static_cast<unsigned>(input_d) > 0) )
        {
          work_short_0 = 1;
        }
        if ( (input_horizontal * facing) < 0
          && (static_cast<unsigned>(input_a) > 0
            || static_cast<unsigned>(input_b) > 0
            || static_cast<unsigned>(input_c) > 0
            || static_cast<unsigned>(input_d) > 0) )
        {
          work_short_0 = 2;
        }
        if (advance_frame_and_dispatch())
        {
          set_action(FighterGetUp);
          if ( work_short_0 == 1 )
            set_action(FighterGetUpForward);
          if ( work_short_0 == 2 )
            set_action(FighterGetUpBack);
        }
        return;
      case FighterDefeated:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 3 )
        {
          stage_projection_enabled = 0;
          if ( color_alpha > 3u )
            color_alpha = color_alpha - 3;
          else
            color_alpha = 0;
        }
        advance_frame_and_dispatch();
        if ( !sequence_time
          && !frame_timer
          && !frame_index
          && sequence_index == 2
          && !lost_match )
        {
          if ( hand_count > 0
            && fighter_category == FighterCategoryStoryOpponent
            && hand[0].record_id >= StoryNoSpellFirst )
          {
            restore_health_to_max();
          }
          set_action(FighterGetUp);
          defeat_state = FighterDefeatNone;
          phase_ready = 1;
        }
        return;
      case FighterGroundStagger:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterGroundGuardCrush:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterGroundGuardCrushAlternate:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterAirGuardCrush:
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        velocity_y = velocity_y - acceleration_y;
        if ((unsigned char)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0f;
          set_action(FighterGroundImpact);
          publish_battle_layout_scalar(2.0f);
        } else if (advance_frame_and_dispatch()) {
          select_sequence(5);
        }
        break;
      case FighterStoryCardCrush:
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        velocity_y = velocity_y - acceleration_y;
        if ((unsigned char)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0f;
          set_action(FighterGroundImpact);
          publish_battle_layout_scalar(2.0f);
        } else if (advance_frame_and_dispatch()) {
          select_sequence(5);
        }
        break;
      case FighterStandingGuardFirst:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterStandingGuardFirst + 1:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterStandingGuardFirst + 2:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterStandingGuardFirst + 3:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterCrouchingGuardFirst:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        return;
      case FighterCrouchingGuardFirst + 1:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        return;
      case FighterCrouchingGuardFirst + 2:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        return;
      case FighterCrouchingGuardFirst + 3:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 0.6000000238418579;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && contact_was_nonprojectile )
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        return;
      case FighterAirGuard:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
          set_action(FighterLand);
          position_y = 0.0;
          zero_velocity_acceleration();
          return;
        }
        if ( work_short_0 > 0 )
          work_short_0 = work_short_0 - 1;
        if ( classify_fighter_x_boundary() && velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 1.0;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
          if ( contact_was_nonprojectile )
            outgoing_push_x = work_short_0 * -2.0;
        }
        if (advance_frame_and_dispatch())
          set_action(FighterFall);
        break;
      case FighterStandingWrongStanceGuardFirst:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          const float first_step = velocity_x + 0.6f;
          const float second_step = first_step + 0.6f;
          if ((velocity_x = second_step) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterStandingWrongStanceGuardFirst + 1:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          const float first_step = velocity_x + 0.6f;
          const float second_step = first_step + 0.6f;
          if ((velocity_x = second_step) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterStandingWrongStanceGuardFirst + 2:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          const float first_step = velocity_x + 0.6f;
          const float second_step = first_step + 0.6f;
          if ((velocity_x = second_step) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterStandingWrongStanceGuardFirst + 3:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          const float first_step = velocity_x + 0.6f;
          const float second_step = first_step + 0.6f;
          if ((velocity_x = second_step) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = (velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        break;
      case FighterCrouchingWrongStanceGuardFirst:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = (static_cast<float>(velocity_x + 0.6000000238418579) + 0.6000000238418579)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        break;
      case FighterCrouchingWrongStanceGuardFirst + 1:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = (static_cast<float>(velocity_x + 0.6000000238418579) + 0.6000000238418579)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        break;
      case FighterCrouchingWrongStanceGuardFirst + 2:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = (static_cast<float>(velocity_x + 0.6000000238418579) + 0.6000000238418579)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        break;
      case FighterCrouchingWrongStanceGuardFirst + 3:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = (static_cast<float>(velocity_x + 0.6000000238418579) + 0.6000000238418579)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && contact_was_nonprojectile)
          outgoing_push_x = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(FighterCrouch);
        break;
      case FighterAirGuardShallow:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
          set_action(FighterLand);
          position_y = 0.0;
          zero_velocity_acceleration();
          return;
        }
        if ( work_short_0 > 0 )
          work_short_0 = work_short_0 - 1;
        if ( classify_fighter_x_boundary() && velocity_x < 0.0 )
        {
          velocity_x = velocity_x + 1.0;
          if ( velocity_x > 0.0 )
            velocity_x = 0.0;
          if ( contact_was_nonprojectile )
            outgoing_push_x = work_short_0 * -2.0;
        }
        if (advance_frame_and_dispatch())
          set_action(FighterFall);
        break;
      case FighterAirRecoverForward:
      case FighterAirRecoverBackward:
        velocity_y = velocity_y - acceleration_y;
        if (static_cast<char>(has_crossed_stage_surface_while_descending())) {
          set_action(FighterLand);
          position_y = 0.0;
          zero_velocity_acceleration();
          return;
        }
        advance_frame_and_dispatch();
        return;
      case FIGHTER_USE_SKILL_CARD:
        // VC8 merges this landing path into case 54.
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        return;

      case FIGHTER_USE_WEATHER_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        if ( sequence_time == 20 )
        {
          emit_effect(CommonEffectWeatherCardCancel, position_x, position_y, facing, 1);
          if ( g_weather == WEATHER_NONE )
          {
            g_weather_timer = 999;
            if ( g_weather_forecast != WEATHER_NONE )
              set_weather(g_weather_forecast, 1);
          }
          else
          {
            weather_card_drain_active = 1;
          }
          dispatch_indexed_sequence_window(0, 1, 60);
        }
        if ( sequence_time >= 20 && !(sequence_time % 7) )
          emit_effect(CommonEffectWeatherCall, position_x, position_y, facing, -1);
        if ( sequence_time >= 20 && !(sequence_time % 5) )
          emit_effect(
              CommonEffectWeatherCallAlternate,
              (static_cast<unsigned int>(selector_random_roll(200)))
                  + position_x - 100.0,
              position_y,
              facing,
              1);
        break;
      case FIGHTER_USE_GAUGE_CARD:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 1 )
        {
          card_gauge += 15;
          if ( !(sequence_time % 15) )
            emit_effect(CommonEffectGaugeCardAura, position_x, position_y, facing, 1);
          if ( !(sequence_time % 10) )
            emit_effect(CommonEffectGaugeCardFlash, position_x, position_y, facing, -1);
          if (sequence_time >= 67) {
            next_sequence_block();
            return;
          }
        }
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          dispatch_indexed_event_member(SystemSoundCardEffect);
        break;
      case FIGHTER_USE_HEALING_CARD:
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && sequence_time >= 40) {
          next_sequence_block();
          return;
        }
        if (advance_frame_and_dispatch())
          set_action(FighterStand);
        if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
        {
          healing_card_frames = 250;
          dispatch_indexed_event_member(SystemSoundCardEffect);
        }
        break;
      case FIGHTER_USE_SPIRIT_REPAIR_CARD:
        resolve_stage_surface_landing_transition();
        if ( sequence_index != 1 )
          goto advance_spirit_repair;
        if (max_spirit < FullSpiritCapacity)
        {
          repair_before = orb_repair_progress;
          if (repair_before < OrbRepairThreshold) {
            // The normal recovery pass completes the orb, not the card pulse.
            if ((orb_repair_progress += 240) >= OrbRepairThreshold)
              orb_repair_progress = OrbRepairThreshold - 1;
          }
        }
        if ( !(sequence_time % 15) )
          emit_effect(CommonEffectRepairCardAura, position_x, position_y, facing, 1);
        if ( !(sequence_time % 10) )
          emit_effect(CommonEffectRepairCardFlash, position_x, position_y, facing, -1);
        if ( sequence_time >= 20 )
        {
          next_sequence_block();
        }
        else
        {
advance_spirit_repair:
          if (advance_frame_and_dispatch())
            set_action(FighterStand);
          if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          {
            dispatch_indexed_event_member(SystemSoundCardEffect);
            spirit += FullSpiritCapacity;
            spirit_capacity = max_spirit;
            if (spirit >= spirit_capacity)
              spirit = spirit_capacity;
          }
        }
        break;
      case FighterStoryIdle:
        resolve_stage_surface_landing_transition();
        if (!velocity_x)
          carry_dash_momentum = 0;
        if (!carry_dash_momentum) {
          zero_velocity_acceleration();
          advance_frame_and_dispatch();
          return;
        }
        if (velocity_x > 0.0) {
          velocity_x = velocity_x - 0.5;
          if (velocity_x < 0.0) {
            zero_velocity_acceleration();
            carry_dash_momentum = 0;
          }
        }
        if (!(velocity_x < 0.0f)
          || (slowed_velocity_x = velocity_x + 0.5,
              velocity_x = slowed_velocity_x,
              !(slowed_velocity_x > 0.0f))) {
          advance_frame_and_dispatch();
          return;
        }
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        advance_frame_and_dispatch();
        return;
      case FighterStoryJump:
      case FighterStoryJump + 1:
      case FighterStoryJump + 2:
        if (!sequence_index) {
          resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && velocity_y < 4.0)
          next_sequence_block();
        advance_frame_and_dispatch();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
          velocity_x = policy_x;
          velocity_y = policy_y;
          acceleration_y = policy_scale;
        }
        return;
        }
        velocity_y = velocity_y - acceleration_y;
        if ((unsigned char)has_crossed_stage_surface_while_descending()) {
          set_action(FighterStoryIdle);
          position_y = stage_surface_height_at_x(this);
          zero_velocity_acceleration();
          return;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
          next_sequence_block();
        advance_frame_and_dispatch();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
          velocity_x = policy_x;
          velocity_y = policy_y;
          acceleration_y = policy_scale;
        }
        return;
      case FighterStoryFall:
        velocity_y = velocity_y - acceleration_y;
        if ( static_cast<char>(has_crossed_stage_surface_while_descending()) )
        {
          set_action(FighterStoryLand);
          zero_velocity_acceleration();
          position_y = stage_surface_height_at_x(this);
        }
        else
        {
          advance_frame_and_dispatch();
        }
        break;
      case FighterStoryWalkForward:
        resolve_stage_surface_landing_transition();
        velocity_x = motion_x;
        advance_frame_and_dispatch();
        break;
      case FighterStoryWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = motion_y;
        advance_frame_and_dispatch();
        break;
      case FighterStoryLand:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(FighterStoryIdle);
        return;
      case FighterStoryExitPose:
        zero_velocity_acceleration();
        advance_frame_and_dispatch();
        if ( !frame_index && !frame_timer && story_pose_exit_requested )
        {
          set_action(FighterStand);
          story_pose_exit_requested = 0;
        }
        break;
      case FighterStoryHighLeap:
        if ( sequence_index == 1 )
        {
          if ( position_y > 1580.0 )
          {
            velocity_y = 0.0;
            position_y = 1580.0;
          }
          if ( work_short_0 == 1 )
          {facing = 1;
            next_sequence_block();
          }
        }
        if ( sequence_index == 2
          && (velocity_y = velocity_y - acceleration_y, (unsigned char)has_crossed_stage_surface_while_descending()) )
        {
          dispatch_indexed_event_member(SystemSoundLand);
          select_sequence(3);
          position_y = stage_surface_height_at_x(this);
          zero_velocity_acceleration();
        }
        else
        {
          if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
          }
          if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          {
            velocity_y = 25.0;
            work_short_4 = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
          }
        }
        break;
      case FighterStoryReturnRight:
        if (sequence_index > 0
          && sequence_index < 4
          && (velocity_y = velocity_y - acceleration_y, (unsigned char)has_crossed_stage_surface_while_descending()))
        {
          dispatch_indexed_event_member(SystemSoundLand);
          position_x = 800.0;facing = -1;
          select_sequence(4);
          position_y = stage_surface_height_at_x(this);
          zero_velocity_acceleration();
        }
        else if (advance_frame_and_dispatch())
        {
          set_action(FighterStoryIdle);
        }
        else if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
        {
          carry_dash_momentum = 0;
          work_float_0 = (800.0 - position_x);
          velocity_x = work_float_0 / 90.0 * facing;
          velocity_y = 11.5;
          acceleration_y = 0.25555557;
        }
        break;
      case FighterStoryReturnLeft:
        if (sequence_index > 0
          && sequence_index < 4
          && (velocity_y = velocity_y - acceleration_y, (unsigned char)has_crossed_stage_surface_while_descending()))
        {
          dispatch_indexed_event_member(SystemSoundLand);
          position_x = 480.0;facing = 1;
          select_sequence(4);
          position_y = stage_surface_height_at_x(this);
          zero_velocity_acceleration();
        }
        else if (advance_frame_and_dispatch())
        {
          set_action(FighterStoryExitPose);
        }
        else if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
        {
          carry_dash_momentum = 0;
          work_float_0 = (480.0 - position_x);
          velocity_x = work_float_0 / 90.0 * facing;
          velocity_y = 11.5;
          acceleration_y = 0.25555557;
        }
        break;
      default:
        goto finish_common_action;
  }
}

} // namespace th105
