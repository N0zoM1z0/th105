#include "characters/RosterObjectPools.hpp"
#include "SakuyaObjectActionEntry.hpp"
#include "characters/CharacterObjectEffects.hpp"
#include "characters/CharacterObjectRuntime.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

// JP1.06a 0x004E8060: SakuyaObject primary slot +0x3C action entry initializer (canonical exact).
// Evidence and finite trials: docs/SAKUYA_OBJECT_ENTRY_2026_10_24.md.
namespace th105 {
// The motion method receives the animation subobject at +0x4.
#define MOTION reinterpret_cast<AnimationObjectBase *>(reinterpret_cast<unsigned char *>(this) + 4)

__forceinline static void select_requested_sequence(::SakuyaObject *entry)
{
    if (entry->spawn_params[2] > 0.0f)
        entry->select_sequence(static_cast<int>(entry->spawn_params[2]));
}

__forceinline static ::SakuyaObject *object_effects(::SakuyaObject *entry)
{
    return reinterpret_cast< ::SakuyaObject *>(entry);
}

__forceinline static void spawn_entry_child(::SakuyaObject *entry, int action,
                                           const float *payload, int count)
{
    object_effects(entry)->spawn_parented_related_object(
        action, entry->position_x, entry->position_y, entry->facing, -1,
        reinterpret_cast<const unsigned *>(payload), count);
}

__forceinline static float random_float(int n) { return static_cast<float>(static_cast<unsigned>(selector_random_roll(n))); }
} // namespace th105

void SakuyaObject::finalize_action()
{
    velocity_x=0.0f; velocity_y=0.0f;
    work_float_0=0.0f; work_float_1=0.0f; work_float_2=0.0f; work_float_3=0.0f;
    graze_count=0; work_float_4=0.0f; work_short_5=0; attack_state.remaining_hits=0;
    work_short_0=0; work_short_1=0; work_short_2=0; work_short_3=0; work_short_4=0;
    switch (current_action) {
    case 800: {
        float payload[4];
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index<=2) {
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 800, payload, 3);
        }
        if (sequence_index>=4 && sequence_index<=6) {
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=7.0f; spawn_entry_child(this, 800, payload, 3);
        }
        return;
    }
    case 801: {
        float payload[4];
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index<=2) {
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 801, payload, 3);
        }
        return;
    }
    case 802:
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index<=2) MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
        return;
    case 803: {
        float payload[4];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[0];
        work_float_1 = 255.0f;
        select_requested_sequence(this);
        if (sequence_index == 0 || sequence_index == 3) {
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            payload[0] = rotation_z;
            payload[1] = 0.0f;
            payload[2] = 2.0f;
            spawn_entry_child(this, 803, payload, 3);
        }
        return;
    }
    case 804:
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this); return;
    case 805:
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this); return;
    case 810:
        rotation_x=0.0f; attack_state.skill_index=0; rotation_y=0.0f; ignores_time_stop=1; select_requested_sequence(this); return;
    case 811: {
        float payload[4];
        attack_state.skill_index=1; attack_state.remaining_hits=3; select_requested_sequence(this);
        if (sequence_index==0) {
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            rotation_z = -atan2_degrees(velocity_y, velocity_x);
            payload[0]=rotation_z; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 811, payload, 3);
        }
        return;
    }
    case 812: {
        float payload[4];
        attack_state.skill_index=2; attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index==0) { payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=1.0f; spawn_entry_child(this, 812, payload, 3); }
        return;
    }
    case 813:
        work_float_0=1.0f; attack_state.skill_index=3; ignores_time_stop=1; select_requested_sequence(this);
        if (sequence_index<=5) {
            rotation_z=random_float(90)-45.0;
            work_short_0=static_cast<short>(selector_random_roll(11));
            work_short_1=static_cast<short>(selector_random_roll(11));
            work_short_2=static_cast<short>(selector_random_roll(11));
            work_short_3=static_cast<short>(selector_random_roll(5));
            work_short_4=static_cast<short>(selector_random_roll(5));
            velocity_x=random_float(9)-4.0;
            velocity_y=-random_float(10)*static_cast<double>(0.1f);
        }
        if (sequence_index==6 || sequence_index==7 || sequence_index==9 || sequence_index==10) {
            velocity_y=spawn_params[1]; velocity_x=spawn_params[0];
        }
        return;
    case 815:
        rotation_x=0.0f; attack_state.skill_index=4; rotation_y=0.0f;
        work_short_0=static_cast<short>(static_cast<int>(position_x));
        work_short_1=static_cast<short>(static_cast<int>(position_y));
        attack_state.remaining_hits=1; attack_state.collision_result=0; rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index==2) work_float_0=0.5f;
        if (sequence_index==3) work_float_0=0.5f;
        if (sequence_index==4) work_float_0=0.6f;
        return;
    case 816: {
        float payload[4];
        attack_state.skill_index=5;
        if (owner_character->skill_levels[5]==4) {
            attack_state.remaining_hits=6; if (spawn_params[3]==1.0f) attack_state.remaining_hits=7;
        } else { attack_state.remaining_hits=5; if (spawn_params[3]==1.0f) attack_state.remaining_hits=6; }
        work_float_1=255.0f; select_requested_sequence(this);
        if (sequence_index==0) {
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            rotation_z = -atan2_degrees(velocity_y, velocity_x);
            payload[0]=rotation_z; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 816, payload, 3);
        }
        return;
    }
    case 817:
        attack_state.skill_index=6;
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index<=2) MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
        return;
    case 818:
        attack_state.skill_index=7; attack_state.remaining_hits=1; rotation_z=spawn_params[0]; attack_state.collision_result=0; select_requested_sequence(this);
        if (sequence_index==0) {
            ignores_time_stop=1;
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
        }
        if (sequence_index==2) { ignores_time_stop=1; scale_x=1.5f; scale_y=1.5f; }
        return;
    case 849: ignores_time_stop=1; select_requested_sequence(this); return;
    case 850:
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this); return;
    case 851: ignores_time_stop=1; color_alpha=0; select_requested_sequence(this); return;
    case 852: {
        scale_y=scale_x=static_cast<float>(random_float(7)*static_cast<double>(0.1f)+1.0);
        rotation_x=static_cast<unsigned>(selector_random_roll(50))+30.0f+(static_cast<unsigned>(selector_random_roll(100))<50)*180;
        rotation_z=random_float(60); rotation_y=random_float(90)-25.0;
        select_requested_sequence(this);
        if (sequence_index==0) velocity_x=random_float(12);
        if (sequence_index==1) {
            attack_state.remaining_hits=1;
            MOTION->set_velocity_polar(static_cast<float>(random_float(90)-45.0),20.0f);
        }
        return;
    }
    case 853: {
        float payload[4];
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index==1) {
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=4.0f; payload[3]=0.0f; spawn_entry_child(this, 853, payload, 4);
            payload[2]=5.0f; spawn_entry_child(this, 853, payload, 4);
        }
        return;
    }
    case 854: color_alpha=0; ignores_time_stop=1; select_requested_sequence(this); return;
    case 855:
        select_requested_sequence(this);
        if (sequence_index==0) {
            velocity_x=random_float(12);
            scale_y=scale_x=static_cast<float>(random_float(9)*static_cast<double>(0.1f)+static_cast<double>(1.7f));
            rotation_x=static_cast<unsigned>(selector_random_roll(50))+30.0f+(static_cast<unsigned>(selector_random_roll(100))<50)*180;
            rotation_z=random_float(60); rotation_y=random_float(90)-25.0;
        }
        if (sequence_index==1) {
            scale_y=2.0f; spawn_params[1]=60.0f; spawn_params[0]=static_cast<unsigned>(selector_random_roll(40))-20.0f; rotation_z=spawn_params[0];
        }
        if (sequence_index==2) {
            attack_state.remaining_hits=1;
            MOTION->set_velocity_polar(static_cast<float>(random_float(80)-40.0),60.0f);
        }
        return;
    case 856: {
        float payload[4];
        attack_state.remaining_hits=1; select_requested_sequence(this);
        if (sequence_index==0) {
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            rotation_z = -atan2_degrees(velocity_y, velocity_x);
            payload[0]=rotation_z; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 856, payload, 3);
        }
        return;
    }
    case 857: {
        float payload[4];
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index==0 || sequence_index==1) {
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            if (sequence_index==0) { payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=2.0f; spawn_entry_child(this, 857, payload, 3); }
            if (sequence_index==1) { payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 857, payload, 3); }
        }
        return;
    }
    case 858: {
        float payload[4];
        attack_state.remaining_hits=1; rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index==0) {
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=1.0f; payload[3]=0.0f; spawn_entry_child(this, 858, payload, 3);
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
        }
        if (sequence_index==2) {
            payload[0]=0.0f; payload[1]=0.0f; payload[2]=3.0f; payload[3]=0.0f;
            object_effects(this)->spawn_unparented_related_object(
                858, position_x, position_y, static_cast<unsigned char>(facing), 1,
                reinterpret_cast<const unsigned *>(payload), 4);
        }
        return;
    }
    case 859: {
        float payload[4];
        select_requested_sequence(this);
        if (sequence_index==0) {
            scale_x=0.0f; scale_y=0.0f; color_alpha=128;
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=1.0f;
            object_effects(this)->spawn_parented_related_object(
                859, position_x, position_y, 1, -1,
                reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 2.0f;
            object_effects(this)->spawn_parented_related_object(
                859, position_x, position_y, 1, -1,
                reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 3.0f;
            object_effects(this)->spawn_parented_related_object(
                859, position_x, position_y, 1, -1,
                reinterpret_cast<const unsigned *>(payload), 3);
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
        }
        if (sequence_index==1) { scale_x=0.0f; scale_y=0.0f; }
        if (sequence_index==2) { rotation_z=random_float(360); scale_x=0.0f; scale_y=0.0f; }
        if (sequence_index==3) { rotation_z=random_float(360); scale_x=0.0f; scale_y=0.0f; }
        if (sequence_index==4) work_float_0=0.75f;
        if (sequence_index==5) work_float_0=0.75f;
        if (sequence_index==6) work_float_0=0.9f;
        return;
    }
    case 900: {
        float payload[4];
        attack_state.remaining_hits=1; select_requested_sequence(this);
        if (sequence_index==0) {
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            rotation_z = -atan2_degrees(velocity_y, velocity_x);
            payload[0]=rotation_z; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 856, payload, 3);
        }
        return;
    }
    case 901: {
        float payload[4];
        select_requested_sequence(this);
        if (sequence_index==0) {
            scale_x=0.0f; scale_y=0.0f; color_alpha=128;
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=1.0f;
            object_effects(this)->spawn_parented_related_object(
                901, position_x, position_y, 1, -1,
                reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 2.0f;
            object_effects(this)->spawn_parented_related_object(
                901, position_x, position_y, 1, -1,
                reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 3.0f;
            object_effects(this)->spawn_parented_related_object(
                901, position_x, position_y, 1, -1,
                reinterpret_cast<const unsigned *>(payload), 3);
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
        }
        if (sequence_index==1) { scale_x=0.0f; scale_y=0.0f; }
        if (sequence_index==2) { rotation_z=random_float(360); scale_x=0.0f; scale_y=0.0f; }
        if (sequence_index==3) { rotation_z=random_float(360); scale_x=0.0f; scale_y=0.0f; }
        if (sequence_index==4) work_float_0=0.75f;
        if (sequence_index==5) work_float_0=0.75f;
        if (sequence_index==6) work_float_0=0.9f;
        if (sequence_index==7) {
            double const heading=spawn_params[0]; attack_state.remaining_hits=1; rotation_z=heading;
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=8.0f; spawn_entry_child(this, 901, payload, 3);
        }
        if (sequence_index==8) rotation_z=spawn_params[0];
        return;
    }
    case 920: {
        float payload[4];
        rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index<=1) {
            work_float_1=10.0f; work_float_0=random_float(10)+20.0;
            if (static_cast<unsigned>(selector_random_roll(100))<50) work_float_0*=-1.0;
            attack_state.remaining_hits=1; ignores_time_stop=1;
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 920, payload, 3);
        }
        if (sequence_index==2) {
            attack_state.remaining_hits=1;
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 920, payload, 3);
        }
        if (sequence_index==3) { ignores_time_stop=1; rotation_z=spawn_params[0]; }
        return;
    }
    case 930: {
        float payload[4];
        rotation_z=spawn_params[0]; select_requested_sequence(this);
        if (sequence_index<=1) {
            work_float_1=10.0f; work_float_0=random_float(10)+20.0;
            if (static_cast<unsigned>(selector_random_roll(100))<50) work_float_0*=-1.0;
            attack_state.remaining_hits=1; ignores_time_stop=1;
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 930, payload, 3);
        }
        if (sequence_index==2) {
            attack_state.remaining_hits=1;
            MOTION->set_velocity_polar(spawn_params[0], spawn_params[1]);
            payload[0]=spawn_params[0]; payload[1]=0.0f; payload[2]=3.0f; spawn_entry_child(this, 930, payload, 3);
        }
        if (sequence_index==3) { ignores_time_stop=1; rotation_z=spawn_params[0]; }
        return;
    }
    case 980: continue_action_980(); return;
    case 998: return;
    case 999:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index==4) { velocity_x=spawn_params[0]; velocity_y=spawn_params[1]; }
        return;
    }
}

namespace th105 {
#undef MOTION
}
