#include <stddef.h>
#include <deque>
#include "battle/Collision.hpp"
#include "battle/SpellRuntime.hpp"
#include "battle/PairEmbeddedMode.hpp"

namespace th105 {

int __cdecl selector_random_roll(int limit);
extern int g_weather;
extern int g_weather_forecast;
extern short g_weather_timer;

struct FighterActionScratchView { void reset(); };

// Target4399C0 is the checked VC8 deque member (94 canonical bytes).
typedef std::deque<FighterSequenceSlot> CommonNativeSequenceDeque;
typedef char CommonNativeSequenceDeque_size[(sizeof(CommonNativeSequenceDeque)==0x14)?1:-1];

// Layout view for the shared CharacterEx action root, not an owning class.
class CharacterExActionStateView {
public:
    virtual void slot_00();
    virtual void slot_04();
    // All 15 roster vtables use the accepted animation interface: +8 at
    // 45BFE0, +C at45C390 and +14 at45C220. The action occupies the low
    // word of a DWORD slot; sequence is a DWORD. This root discards results.
    virtual int set_action(short action);
    virtual int set_sequence(int sequence);
    virtual void slot_10();
    virtual unsigned char next_sequence_block();

    unsigned char resolve_stage_surface_landing_transition();
    unsigned char advance_frame_and_dispatch();
    signed char classify_fighter_x_boundary();
    void publish_battle_layout_scalar(float value);
    void dispatch_indexed_event_member(unsigned index);
    // Callers pass the stored direction byte without sign extension in the
    // int stack slot; signed facing arithmetic is a separate consumer.
    void emit_fighter_effect_433cc0(int effect_code, float x, float y, int direction, int trailing_value);
    void dispatch_indexed_sequence_window_45c8b0(signed char relative_index, int outcome, int source_token);
    void zero_velocity_acceleration();
    int has_crossed_stage_surface_while_descending();
    void copy_action_word_176_to_174();
    void update_common_action_state();

    FighterActionScratchView *action_scratch()
    {
        return reinterpret_cast<FighterActionScratchView *>(reserved_004);
    }

    unsigned char reserved_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float acceleration_x;
    float acceleration_y;
    signed char facing;
    unsigned char reserved_105[3];
    float center_x;
    float center_y;
    unsigned char reserved_110[3];
    unsigned char color_alpha;
    unsigned char reserved_114[0x18];
    float rotation_z;
    EventSubobject130 event_130;
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char reserved_148[4];
    short frame_duration;
    unsigned char reserved_14e[0x330];
    unsigned char landing_slide;
    unsigned char reserved_47f[3];
    short spirit;
    short max_spirit;
    unsigned char reserved_486[2];
    short word_488;
    unsigned char reserved_48a[6];
    unsigned char hit_by_melee;
    unsigned char reserved_491[0x23];
    short word_4b4;
    unsigned char byte_4b6;
    unsigned char reserved_4b7[0x32];
    unsigned char terminal_pending_4e9;
    unsigned char reserved_4ea;
    unsigned char terminal_finalize_4eb;
    unsigned char byte_4ec;
    unsigned char reserved_4ed[0x6b];
    short card_gauge;
    signed char hand_count;
    signed char hand_size;
    CommonNativeSequenceDeque sequence_controller_55c;
    unsigned char reserved_570[0x13c];
    float peer_component_6ac;
    unsigned char reserved_6b0[4];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    unsigned char reserved_6cc[0x60];
    unsigned char fighter_category;
    unsigned char reserved_72d[3];
    short work_short_0;
    short work_short_1;
    unsigned char reserved_734[4];
    short work_short_4;
    unsigned char reserved_73a[2];
    float work_float_0;
    unsigned char reserved_740[0x36];
    short flag_776;
    float motion_x;
    float motion_y;
    float policy_x;
    float policy_y;
    float policy_scale;
    unsigned char reserved_78c[0x14];
    short default_center_x;
    short default_center_y;
};

#define OFFCHECK(field, off) typedef char FighterCommonActionState_##field[(offsetof(CharacterExActionStateView, field)==off)?1:-1]
OFFCHECK(reserved_004,0x004); OFFCHECK(current_action,0x13c); OFFCHECK(sequence_time,0x144); OFFCHECK(frame_duration,0x14c);
OFFCHECK(landing_slide,0x47e);
OFFCHECK(sequence_controller_55c,0x55c); OFFCHECK(peer_component_6ac,0x6ac); OFFCHECK(fighter_category,0x72c);
OFFCHECK(work_short_0,0x730); OFFCHECK(flag_776,0x776); OFFCHECK(default_center_y,0x7a2);
typedef char FighterCommonActionState_size[(sizeof(CharacterExActionStateView)==0x7a4)?1:-1];
#undef OFFCHECK

float __fastcall stage_surface_height_at_x(CharacterExActionStateView *fighter);

void CharacterExActionStateView::update_common_action_state()
{
  double v30; // st7
  int v32; // eax
  int v33; // ecx
  int v34; // eax
  __int16 v35; // ax
  int v36; // eax
  unsigned __int8 v37; // al
  __int16 v40; // ax
  __int16 v41; // ax
  char v42; // al
  int v45; // edx
  __int16 v46; // ax
  __int16 v48; // ax
  char v50; // al
  int v52; // eax
  double v53; // st7
  int v57; // ecx
  double v58; // st7
  int v62; // ecx
  double v63; // st7
  float v65; // [esp+8h] [ebp-1Ch]
  float v80; // [esp+20h] [ebp-4h]
  int v85; // [esp+20h] [ebp-4h]
  int v86; // [esp+20h] [ebp-4h]
  float v87; // [esp+20h] [ebp-4h]
  float v88; // [esp+20h] [ebp-4h]
  float v89; // [esp+20h] [ebp-4h]
  float v90; // [esp+20h] [ebp-4h]
  float v91; // [esp+20h] [ebp-4h]
  float v92; // [esp+20h] [ebp-4h]
  float v93; // [esp+20h] [ebp-4h]
  float v94; // [esp+20h] [ebp-4h]
  float v95; // [esp+20h] [ebp-4h]
  float v96; // [esp+20h] [ebp-4h]
  float v97; // [esp+20h] [ebp-4h]
  float v98; // [esp+20h] [ebp-4h]
  float v107; // [esp+20h] [ebp-4h]
  float v108; // [esp+20h] [ebp-4h]
  float v109; // [esp+20h] [ebp-4h]
  float v110; // [esp+20h] [ebp-4h]
  float v111; // [esp+20h] [ebp-4h]
  float v112; // [esp+20h] [ebp-4h]
  float v113; // [esp+20h] [ebp-4h]
  float v114; // [esp+20h] [ebp-4h]
  float v115; // [esp+20h] [ebp-4h]
  float v117; // [esp+20h] [ebp-4h]
  float v118; // [esp+20h] [ebp-4h]
  float v119; // [esp+20h] [ebp-4h]
  float v120; // [esp+20h] [ebp-4h]
  const int action = current_action;
  switch (action) {
      // The switch exit keeps this clamp ahead of the later copies.
      case 50:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0) {
          if ((velocity_x = static_cast<float>(velocity_x + 3.0)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 51:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0) {
          const float adjusted = static_cast<float>(velocity_x + 3.0);
          velocity_x = adjusted;
          if (adjusted > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 52:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0) {
          float adjusted;
          adjusted = static_cast<float>(velocity_x + 3.0);
          velocity_x = adjusted;
          if (adjusted > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 53:
      case 59:
      case 65:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0 && work_short_1 == 0) {
          if ((velocity_x = static_cast<float>(velocity_x + 1.5)) > 0.0)
            velocity_x = 0.0f;
        }
        if (velocity_x > 0.0 && work_short_1 == 1) {
          if ((velocity_x = static_cast<float>(velocity_x - 0.75)) < 0.0)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && velocity_x < -8.0f) {
          velocity_x = -velocity_x;
          work_short_1 = 1;
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(0x16u);
        }
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 54:
      case 60:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(0);
        return;

      case 55:
      case 61:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
          if ((velocity_x = static_cast<float>(velocity_x - 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 56:
      case 57:
      case 58:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = static_cast<float>(velocity_x + 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 62:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = static_cast<float>(velocity_x + 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 63:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = static_cast<float>(velocity_x + 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 64:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          if ((velocity_x = static_cast<float>(velocity_x + 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 66:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 67:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
          if ((velocity_x = static_cast<float>(velocity_x - 1.5)) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 70: {
        const short direction = work_short_0;
        if (direction > 0) {
          if (velocity_x > 2.0f)
            velocity_x = static_cast<float>(velocity_x - 0.5);
          if (velocity_x < 2.0f)
            velocity_x = 2.0f;
        }
        if (direction < 0) {
          if (velocity_x < -2.0f)
            velocity_x = static_cast<float>(velocity_x + 0.5);
          if (velocity_x > -2.0f)
            velocity_x = -2.0f;
        }
        velocity_y -= acceleration_y;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
          if ((velocity_x = static_cast<float>(velocity_x + 1.0)) > 0.0f)
            velocity_x = 0.0f;
          if (hit_by_melee)
            peer_component_6ac = velocity_x;
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          zero_velocity_acceleration();
          position_y = 0.0f;
          set_action(10);
          return;
        }
        if (advance_frame_and_dispatch())
          set_action(9);
        return;
      }

      case 71:
        // The switch exit keeps this landing sequence as the shared copy.
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        v80 = velocity_y - acceleration_y;
        velocity_y = v80;
        if (v80 > 0.0)
          velocity_y = v80 - acceleration_y;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(97);
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(0x16u);
          break;
        }
        if (work_short_0 > 0)
          --work_short_0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0) {
          if ((velocity_x = static_cast<float>(velocity_x + 1.0)) > 0.0f)
            velocity_x = 0.0f;
          if (hit_by_melee)
            peer_component_6ac = static_cast<float>((double)work_short_0 * -2.0);
        }
        advance_frame_and_dispatch();
        return;

      case 72:
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        velocity_y -= acceleration_y;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(97);
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(0x16u);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x < 0.0) {
          if ((velocity_x = static_cast<float>(velocity_x + 1.0)) > 0.0f)
            velocity_x = 0.0f;
          if (hit_by_melee)
            peer_component_6ac = velocity_x;
        }
        advance_frame_and_dispatch();
        return;

      case 73:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(97);
          publish_battle_layout_scalar(5.0f);
          dispatch_indexed_event_member(0x16u);
          break;
        }
        advance_frame_and_dispatch();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1 && velocity_y != 0.0f) {
          if (velocity_x == 0.0f)
            set_sequence(3);
          else
            set_sequence(2);
          break;
        }
        if (--work_short_0 < 0)
          work_short_0 = 0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0) {
          if ((velocity_x = static_cast<float>(velocity_x + 2.5)) > 0.0f)
            velocity_x = 0.0f;
          if (hit_by_melee)
            peer_component_6ac = static_cast<float>((double)work_short_0 * -2.0);
        }
        return;

      case 74:
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
          set_action(76);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
          set_action(78);
          break;
        }
        velocity_y -= acceleration_y;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(97);
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(0x16u);
        } else {
          advance_frame_and_dispatch();
        }
        break;

      case 75:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(97);
          publish_battle_layout_scalar(5.0f);
          dispatch_indexed_event_member(0x16u);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
          set_action(76);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
          set_action(78);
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
          set_sequence(3);
        else
          set_sequence(2);
        break;

      case 76:
        if (sequence_index > 0)
          rotation_z -= 30.0f;
        velocity_y -= acceleration_y;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          dispatch_indexed_event_member(0x16u);
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(97);
          rotation_z = 0.0f;
          publish_battle_layout_scalar(2.0f);
          action_scratch()->reset();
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

      case 77:
        rotation_z -= 30.0f;
        velocity_y -= acceleration_y;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          dispatch_indexed_event_member(0x16u);
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(97);
          rotation_z = 0.0f;
          publish_battle_layout_scalar(2.0f);
          action_scratch()->reset();
          return;
        }
        advance_frame_and_dispatch();
        return;

      case 78:
        velocity_y -= acceleration_y;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          dispatch_indexed_event_member(0x16u);
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(97);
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

      case 88:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0;
          set_action(89);
          publish_battle_layout_scalar(5.0f);
          dispatch_indexed_event_member(0x16u);
          break;
        }
        advance_frame_and_dispatch();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1 && velocity_y != 0.0f) {
          if (velocity_x == 0.0f)
            set_sequence(3);
          else
            set_sequence(2);
          break;
        }
        if (--work_short_0 < 0)
          work_short_0 = 0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0) {
          if ((velocity_x = static_cast<float>(velocity_x + 2.5)) > 0.0f)
            velocity_x = 0.0f;
          if (hit_by_melee)
            peer_component_6ac = static_cast<float>((double)work_short_0 * -2.0);
        }
        return;
      case 89:
        if ( sequence_index > 0
          && (rotation_z = rotation_z - 40.0,
              velocity_y = velocity_y - acceleration_y,
              (unsigned __int8)has_crossed_stage_surface_while_descending()) )
        {
          v30 = velocity_y;
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)v30;
          zero_velocity_acceleration();position_y = 0.0;
          set_action(97);
          rotation_z = 0.0;
          publish_battle_layout_scalar(2.0);
          action_scratch()->reset();
          dispatch_indexed_event_member(0x16u);
        }
        else
        {
          advance_frame_and_dispatch();
          if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          {
            v32 = default_center_x;
            v33 = default_center_y;
            v85 = -work_short_1;
            velocity_x = (double)work_short_0 * 0.0025f;
            velocity_y = 0.0025f * v85;
            acceleration_y = 0.25;
            center_x = (float)v32;
            center_y = (float)v33;
          }
        }
        return;
      case 97:
        // These input dwords use unsigned thresholds (JA/JBE), not signed
        // comparisons; retain that interpretation independently of storage.
        if ( sequence_index == 3 )
          resolve_stage_surface_landing_transition();
        v34 = input_horizontal * facing;
        if ( v34 > 0
          && (static_cast<unsigned>(input_a) > 0
            || static_cast<unsigned>(input_b) > 0
            || static_cast<unsigned>(input_c) > 0
            || static_cast<unsigned>(input_d) > 0) )
        {
          work_short_0 = 1;
        }
        if ( v34 < 0
          && (static_cast<unsigned>(input_a) > 0
            || static_cast<unsigned>(input_b) > 0
            || static_cast<unsigned>(input_c) > 0
            || static_cast<unsigned>(input_d) > 0) )
        {
          work_short_0 = 2;
        }
        v35 = sequence_index;
        if ( (v35 == 1 || v35 == 2)
          && (velocity_y = velocity_y - acceleration_y, (unsigned __int8)has_crossed_stage_surface_while_descending()) )
        {
          position_y = 0.0;
          zero_velocity_acceleration();
          set_sequence(3);
        }
        else
        {
          if (advance_frame_and_dispatch())
          {
            set_action(98);
            if ( terminal_pending_4e9 )
              set_action(99);
          }
          if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          {
            v86 = -work_short_1;
            velocity_x = (double)work_short_0 * 0.005f;
            velocity_y = 0.005f * v86;
            acceleration_y = 2.0;
          }
        }
        return;
      case 98:
        resolve_stage_surface_landing_transition();
        v36 = input_horizontal * facing;
        if ( v36 > 0
          && (static_cast<unsigned>(input_a) > 0
            || static_cast<unsigned>(input_b) > 0
            || static_cast<unsigned>(input_c) > 0
            || static_cast<unsigned>(input_d) > 0) )
        {
          work_short_0 = 1;
        }
        if ( v36 < 0
          && (static_cast<unsigned>(input_a) > 0
            || static_cast<unsigned>(input_b) > 0
            || static_cast<unsigned>(input_c) > 0
            || static_cast<unsigned>(input_d) > 0) )
        {
          work_short_0 = 2;
        }
        if (advance_frame_and_dispatch())
        {
          set_action(199);
          if ( work_short_0 == 1 )
            set_action(197);
          if ( work_short_0 == 2 )
            set_action(198);
        }
        return;
      case 99:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 3 )
        {
          v37 = color_alpha;
          event_130.storage_00[5] = 0;
          if ( v37 > 3u )
            color_alpha = v37 - 3;
          else
            color_alpha = 0;
        }
        advance_frame_and_dispatch();
        if ( !sequence_time
          && !frame_timer
          && !frame_index
          && sequence_index == 2
          && !terminal_finalize_4eb )
        {
          if ( hand_count > 0
            && fighter_category == 2
            && sequence_controller_55c[0].record_id_00 >= 248 )
          {
            copy_action_word_176_to_174();
          }
          set_action(199);
          terminal_pending_4e9 = 0;
          byte_4ec = 1;
        }
        return;
      case 140:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v87 = velocity_x + 0.6000000238418579;
          velocity_x = v87;
          if ( v87 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 143:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v88 = velocity_x + 0.6000000238418579;
          velocity_x = v88;
          if ( v88 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 144:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v89 = velocity_x + 0.6000000238418579;
          velocity_x = v89;
          if ( v89 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 145:
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        velocity_y = velocity_y - acceleration_y;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0f;
          set_action(97);
          publish_battle_layout_scalar(2.0f);
        } else if (advance_frame_and_dispatch()) {
          set_sequence(5);
        }
        break;
      case 149:
        if (sequence_index == 1 && velocity_y < 2.0) {
          next_sequence_block();
          return;
        }
        velocity_y = velocity_y - acceleration_y;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          work_short_0 = 100 * (int)velocity_x;
          work_short_1 = 100 * (int)velocity_y;
          zero_velocity_acceleration();
          position_y = 0.0f;
          set_action(97);
          publish_battle_layout_scalar(2.0f);
        } else if (advance_frame_and_dispatch()) {
          set_sequence(5);
        }
        break;
      case 150:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v90 = velocity_x + 0.6000000238418579;
          velocity_x = v90;
          if ( v90 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 151:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v91 = velocity_x + 0.6000000238418579;
          velocity_x = v91;
          if ( v91 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 152:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v92 = velocity_x + 0.6000000238418579;
          velocity_x = v92;
          if ( v92 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 153:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v93 = velocity_x + 0.6000000238418579;
          velocity_x = v93;
          if ( v93 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 154:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v94 = velocity_x + 0.6000000238418579;
          velocity_x = v94;
          if ( v94 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        return;
      case 155:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v95 = velocity_x + 0.6000000238418579;
          velocity_x = v95;
          if ( v95 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        return;
      case 156:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v96 = velocity_x + 0.6000000238418579;
          velocity_x = v96;
          if ( v96 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        return;
      case 157:
        resolve_stage_surface_landing_transition();
        if ( velocity_x < 0.0 )
        {
          v97 = velocity_x + 0.6000000238418579;
          velocity_x = v97;
          if ( v97 > 0.0 )
            velocity_x = 0.0;
        }
        if ( classify_fighter_x_boundary() && hit_by_melee )
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        return;
      case 158:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned __int8)has_crossed_stage_surface_while_descending() )
        {
          set_action(10);
          position_y = 0.0;
          zero_velocity_acceleration();
          return;
        }
        v40 = work_short_0;
        if ( v40 > 0 )
          work_short_0 = v40 - 1;
        if ( classify_fighter_x_boundary() && velocity_x < 0.0 )
        {
          v98 = velocity_x + 1.0;
          velocity_x = v98;
          if ( v98 > 0.0 )
            velocity_x = 0.0;
          if ( hit_by_melee )
            peer_component_6ac = (double)work_short_0 * -2.0;
        }
        if (advance_frame_and_dispatch())
          set_action(9);
        break;
      case 159:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          const float first_step = velocity_x + static_cast<double>(0.6f);
          const float second_step = first_step + static_cast<double>(0.6f);
          if ((velocity_x = second_step) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 160:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          const float first_step = velocity_x + static_cast<double>(0.6f);
          const float second_step = first_step + static_cast<double>(0.6f);
          if ((velocity_x = second_step) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 161:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          const float first_step = velocity_x + static_cast<double>(0.6f);
          const float second_step = first_step + static_cast<double>(0.6f);
          if ((velocity_x = second_step) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 162:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          const float first_step = velocity_x + static_cast<double>(0.6f);
          const float second_step = first_step + static_cast<double>(0.6f);
          if ((velocity_x = second_step) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = static_cast<float>(velocity_x * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 163:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          v107 = velocity_x + 0.6000000238418579;
          v108 = v107 + 0.6000000238418579;
          if ((velocity_x = v108) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        break;
      case 164:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          v109 = velocity_x + 0.6000000238418579;
          v110 = v109 + 0.6000000238418579;
          if ((velocity_x = v110) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        break;
      case 165:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          v111 = velocity_x + 0.6000000238418579;
          v112 = v111 + 0.6000000238418579;
          if ((velocity_x = v112) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        break;
      case 166:
        resolve_stage_surface_landing_transition();
        if (velocity_x < 0.0f) {
          v113 = velocity_x + 0.6000000238418579;
          v114 = v113 + 0.6000000238418579;
          if ((velocity_x = v114) > 0.0f)
            velocity_x = 0.0f;
        }
        if (classify_fighter_x_boundary() && hit_by_melee)
          peer_component_6ac = velocity_x * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        break;
      case 167:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned __int8)has_crossed_stage_surface_while_descending() )
        {
          set_action(10);
          position_y = 0.0;
          zero_velocity_acceleration();
          return;
        }
        v41 = work_short_0;
        if ( v41 > 0 )
          work_short_0 = v41 - 1;
        if ( classify_fighter_x_boundary() && velocity_x < 0.0 )
        {
          v115 = velocity_x + 1.0;
          velocity_x = v115;
          if ( v115 > 0.0 )
            velocity_x = 0.0;
          if ( hit_by_melee )
            peer_component_6ac = (double)work_short_0 * -2.0;
        }
        if (advance_frame_and_dispatch())
          set_action(9);
        break;
      case 180:
      case 181:
        velocity_y = velocity_y - acceleration_y;
        v42 = has_crossed_stage_surface_while_descending();
        if (v42) {
LABEL_357:
          set_action(10);
          position_y = 0.0;
          zero_velocity_acceleration();
          return;
        }
        advance_frame_and_dispatch();
        return;
      case 690:
        // VC8 merges this landing path into case 54.
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(0);
        return;

      case 691:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(0);
        if ( sequence_time == 20 )
        {
          emit_fighter_effect_433cc0(70, position_x, position_y, static_cast<unsigned char>(facing), 1);
          if ( g_weather == 16 )
          {
            g_weather_timer = 999;
            if ( g_weather_forecast != 16 )
              reinterpret_cast<PairEmbeddedModeView *>(&event_130)->set_weather(g_weather_forecast, 1);
          }
          else
          {
            byte_4b6 = 1;
          }
          dispatch_indexed_sequence_window_45c8b0(0, 1, 60);
        }
        if ( sequence_time >= 20 && !(sequence_time % 7) )
          emit_fighter_effect_433cc0(135, position_x, position_y, static_cast<unsigned char>(facing), -1);
        if ( sequence_time >= 20 && !(sequence_time % 5) )
          emit_fighter_effect_433cc0(
              136,
              static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))
                  + position_x - 100.0,
              position_y,
              static_cast<unsigned char>(facing),
              1);
        break;
      case 692:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 1 )
        {
          v45 = sequence_time % 15;
          card_gauge += 15;
          if ( !v45 )
            emit_fighter_effect_433cc0(153, position_x, position_y, static_cast<unsigned char>(facing), 1);
          if ( !(sequence_time % 10) )
            emit_fighter_effect_433cc0(152, position_x, position_y, static_cast<unsigned char>(facing), -1);
          if (sequence_time >= 67) {
            next_sequence_block();
            return;
          }
        }
        if (advance_frame_and_dispatch())
          set_action(0);
        if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          dispatch_indexed_event_member(0x38u);
        break;
      case 693:
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && sequence_time >= 40) {
          next_sequence_block();
          return;
        }
        if (advance_frame_and_dispatch())
          set_action(0);
        if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
        {
          word_4b4 = 250;
          dispatch_indexed_event_member(0x38u);
        }
        break;
      case 694:
        resolve_stage_surface_landing_transition();
        if ( sequence_index != 1 )
          goto LABEL_522;
        if ( max_spirit < 1000 )
        {
          v46 = word_488;
          if (v46 < 4800) {
            if ((word_488 += 240) >= 4800)
              word_488 = 4799;
          }
        }
        if ( !(sequence_time % 15) )
          emit_fighter_effect_433cc0(155, position_x, position_y, static_cast<unsigned char>(facing), 1);
        if ( !(sequence_time % 10) )
          emit_fighter_effect_433cc0(154, position_x, position_y, static_cast<unsigned char>(facing), -1);
        if ( sequence_time >= 20 )
        {
LABEL_444:
          next_sequence_block();
        }
        else
        {
LABEL_522:
          if (advance_frame_and_dispatch())
            set_action(0);
          if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          {
            dispatch_indexed_event_member(0x38u);
            spirit += 1000;
            v48 = max_spirit;
            if ( spirit >= v48 )
              spirit = v48;
          }
        }
        break;
      case 700:
        resolve_stage_surface_landing_transition();
        if (!velocity_x)
          landing_slide = 0;
        if (!landing_slide) {
          zero_velocity_acceleration();
          advance_frame_and_dispatch();
          return;
        }
        if (velocity_x > 0.0) {
          v117 = velocity_x - 0.5;
          velocity_x = v117;
          if (v117 < 0.0) {
            zero_velocity_acceleration();
            landing_slide = 0;
          }
        }
        if (!(velocity_x < 0.0f)
          || (v118 = velocity_x + 0.5,
              velocity_x = v118,
              !(v118 > 0.0f))) {
          advance_frame_and_dispatch();
          return;
        }
        zero_velocity_acceleration();
        landing_slide = 0;
        advance_frame_and_dispatch();
        return;
      case 701:
      case 702:
      case 703:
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
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          set_action(700);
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
      case 704:
        velocity_y = velocity_y - acceleration_y;
        v50 = has_crossed_stage_surface_while_descending();
        if ( v50 )
        {
          set_action(709);
          zero_velocity_acceleration();
          position_y = stage_surface_height_at_x(this);
        }
        else
        {
          advance_frame_and_dispatch();
        }
        break;
      case 705:
        resolve_stage_surface_landing_transition();
        velocity_x = motion_x;
        advance_frame_and_dispatch();
        break;
      case 706:
        resolve_stage_surface_landing_transition();
        velocity_x = motion_y;
        advance_frame_and_dispatch();
        break;
      case 709:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(700);
        return;
      case 789:
        zero_velocity_acceleration();
        advance_frame_and_dispatch();
        if ( !frame_index && !frame_timer && flag_776 )
        {
          set_action(0);
          flag_776 = 0;
        }
        break;
      case 790:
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
          && (velocity_y = velocity_y - acceleration_y, (unsigned __int8)has_crossed_stage_surface_while_descending()) )
        {
          dispatch_indexed_event_member(0x1Eu);
          set_sequence(3);
          position_y = stage_surface_height_at_x(this);
          zero_velocity_acceleration();
        }
        else
        {
          if (advance_frame_and_dispatch()) {
            set_action(0);
            return;
          }
          if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
          {
            v52 = static_cast<unsigned char>(facing);
            velocity_y = 25.0;
            v53 = position_y;
            work_short_4 = 0;
            v65 = v53;
            emit_fighter_effect_433cc0(63, position_x, v65, v52, 1);
          }
        }
        break;
      case 796:
        if (sequence_index > 0
          && sequence_index < 4
          && (velocity_y = velocity_y - acceleration_y, (unsigned __int8)has_crossed_stage_surface_while_descending()))
        {
          dispatch_indexed_event_member(0x1Eu);
          position_x = 800.0;facing = -1;
          set_sequence(4);
          position_y = stage_surface_height_at_x(this);
          zero_velocity_acceleration();
        }
        else if (advance_frame_and_dispatch())
        {
          set_action(700);
        }
        else if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
        {
          v57 = facing;
          v58 = 800.0 - position_x;
          landing_slide = 0;
          v119 = v58;
          work_float_0 = v119;
          velocity_x = v119 / 90.0 * (double)v57;
          velocity_y = 11.5;
          acceleration_y = 0.25555557;
        }
        break;
      case 799:
        if (sequence_index > 0
          && sequence_index < 4
          && (velocity_y = velocity_y - acceleration_y, (unsigned __int8)has_crossed_stage_surface_while_descending()))
        {
          dispatch_indexed_event_member(0x1Eu);
          position_x = 480.0;facing = 1;
          set_sequence(4);
          position_y = stage_surface_height_at_x(this);
          zero_velocity_acceleration();
        }
        else if (advance_frame_and_dispatch())
        {
          set_action(789);
        }
        else if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
        {
          v62 = facing;
          v63 = 480.0 - position_x;
          landing_slide = 0;
          v120 = v63;
          work_float_0 = v120;
          velocity_x = v120 / 90.0 * (double)v62;
          velocity_y = 11.5;
          acceleration_y = 0.25555557;
        }
        break;
      default:
        goto finish_common_action;
  }
}

} // namespace th105
