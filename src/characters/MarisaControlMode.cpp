#include <stddef.h>
#include "battle/Collision.hpp"
#include "battle/SpellRuntime.hpp"

namespace th105 {

int __cdecl selector_random_roll(int limit);

struct MarisaControlPeerView {
    unsigned char unknown_000[0x174];
    short value_174;
};

// Partial runtime view only: never instantiate or embed as a complete owner.
class MarisaControlModeView {
public:
    virtual void slot_00();
    virtual void slot_04();
    virtual int set_action(short action);
    virtual int set_sequence(short sequence);
    virtual void slot_10();
    virtual void slot_14();
    virtual void slot_18();
    virtual void slot_1c();
    virtual void slot_20();
    virtual void slot_24();
    virtual void slot_28();
    virtual void slot_2c();
    virtual void slot_30();
    virtual void slot_34();
    virtual void slot_38();
    virtual void slot_3c();
    virtual void slot_40();
    virtual void slot_44();
    virtual void slot_48();
    virtual void slot_4c();
    virtual void slot_50();
    virtual void slot_54();
    virtual void update_cpu_action_policy();

    void update_control_mode();
    void face_opponent_and_flip_horizontal_velocity();

    unsigned char unknown_004[0xe8];
    float position_x;
    unsigned char unknown_0f0[0x14];
    signed char facing;
    unsigned char unknown_105[0x37];
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x30];
    MarisaControlPeerView *other_fighter_170;
    unsigned char unknown_174[0x3e6];
    signed char sequence_state_55a;
    signed char sequence_state_55b;
    FighterSequenceController sequence_controller_55c;
    unsigned char unknown_570[0x144];
    int control_6b4;
    int control_6b8;
    int control_6bc;
    int control_6c0;
    int control_6c4;
    int control_6c8;
    int control_6cc;
    int control_6d0;
    unsigned char unknown_6d4[0x50];
    int command_flags_724;
    int command_flags_728;
    unsigned char unknown_72c[0x38];
    short policy_counter_764;
    short policy_counter_766;
    short policy_counter_768;
    short policy_counter_76a;
    short policy_counter_76c;
    unsigned char unknown_76e[0x12];
    float policy_x_780;
    float policy_y_784;
    float policy_scale_788;
};

typedef char MarisaControl_action_offset[
    offsetof(MarisaControlModeView, current_action) == 0x13c ? 1 : -1];
typedef char MarisaControl_sequence_offset[
    offsetof(MarisaControlModeView, sequence_controller_55c) == 0x55c ? 1 : -1];
typedef char MarisaControl_policy_offset[
    offsetof(MarisaControlModeView, policy_counter_764) == 0x764 ? 1 : -1];

void MarisaControlModeView::update_control_mode()
{
    --policy_counter_768;
    command_flags_724 = 0;
    command_flags_728 = 0;
    control_6b4 = 0;
    control_6b8 = 0;
    control_6bc = 0;
    control_6c0 = 0;
    control_6c4 = 0;
    control_6c8 = 0;
    control_6cc = 0;
    control_6d0 = 0;

    if (current_action > 49 && current_action < 150) {
        policy_counter_76c = 0;
        policy_counter_76a = 0;
        policy_counter_766 = 0;
        policy_counter_768 = 0;
        policy_counter_764 = 0;
    }
    if (current_action <= 199) {
        policy_counter_76c = 0;
        policy_counter_764 = 0;
    }

    if (sequence_state_55a < 1)
        return;

    const short record_id = sequence_controller_55c.entry_at_checked(0)->record_id_00;
    switch (record_id) {
    case 0:
    case 1:
    case 2:
    case 3: {
        if (policy_counter_76a == 0) {
            if (current_action == 700 || current_action == 0) {
                set_action(770);
                policy_counter_76a = 1;
                return;
            }
        }
        if (policy_counter_76a == 1 && other_fighter_170->value_174 > 0 &&
            (current_action == 700 || current_action == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x_780 = -static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(10))) - 10.0;
            policy_y_784 = 12.0f;
            policy_scale_788 = 0.5f;
            set_action(703);
            policy_counter_76a = 2;
            return;
        }
        if (policy_counter_76a == 2) {
            if (other_fighter_170->value_174 > 0) {
                if (current_action == 700 || current_action == 0) {
                    set_action(710);
                    policy_counter_76a = 3;
                    if (static_cast<unsigned int>(selector_random_roll(100)) < 50)
                        policy_counter_76a = 4;
                    return;
                }
            } else {
                policy_counter_76a = 1;
            }
        }
        if (policy_counter_76a == 3 && other_fighter_170->value_174 > 0 &&
            (current_action == 700 || current_action == 0)) {
            if (position_x > 640.0f) facing = -1;
            else facing = 1;
            policy_x_780 = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(10))) + 10.0;
            policy_y_784 = 12.5f;
            policy_scale_788 = 0.4f;
            set_action(702);
            policy_counter_76a = 2;
            return;
        }
        if (policy_counter_76a == 4 && other_fighter_170->value_174 > 0 &&
            (current_action == 700 || current_action == 0)) {
            set_action(711);
            policy_counter_76a = 3;
        }
        return;
    }

    case 4:
    case 5:
    case 6:
    case 7: {
        if (policy_counter_76a == 0) {
            if (current_action == 700 || current_action == 0) {
                set_action(770);
                policy_counter_76a = 1;
                return;
            }
        }
        if (policy_counter_76a == 1 && (current_action == 700 || current_action == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(720);
            policy_counter_76a = 2;
            return;
        }
        if (policy_counter_76a == 2 && current_action == 720 && sequence_index == 4) {
            policy_counter_76a = 3;
            return;
        }
        if (policy_counter_76a == 3 && current_action == 720 && sequence_index == 4 &&
            policy_counter_768 <= 0) {
            policy_counter_76a = static_cast<short>(
                static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(3))) + 4.0);
            set_sequence(policy_counter_76a + 1);
            if (policy_counter_76a == 4)
                policy_counter_768 = 80;
            if (policy_counter_76a == 5)
                policy_counter_768 = 150;
            if (policy_counter_76a == 6)
                policy_counter_768 = 240;
        }
        if (policy_counter_76a == 4 && current_action == 720 && sequence_index == 5 &&
            policy_counter_768 <= 0) {
            policy_counter_76a = 7;
            set_sequence(4);
            policy_counter_768 = 80;
        }
        if (policy_counter_76a == 5 && current_action == 720 && sequence_index == 6 &&
            policy_counter_768 <= 0) {
            policy_counter_76a = 7;
            set_sequence(4);
            policy_counter_768 = 80;
        }
        if (policy_counter_76a == 6 && current_action == 720 && sequence_index == 7 &&
            policy_counter_768 <= 0) {
            policy_counter_76a = 7;
            set_sequence(4);
            policy_counter_768 = 80;
        }
        if (policy_counter_76a == 7 && current_action == 720 && sequence_index == 4 &&
            policy_counter_768 <= 0) {
            policy_counter_76a = 3;
            set_sequence(2);
            policy_counter_768 = 30;
        }
        return;
    }

    case 8:
    case 9:
    case 10:
    case 11: {
        if (policy_counter_76a == 0) {
            if (current_action == 700 || current_action == 0) {
                set_action(770);
                policy_counter_76a = 1;
                return;
            }
        }
        if (policy_counter_76a == 1 && other_fighter_170->value_174 > 0 &&
            (current_action == 700 || current_action == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x_780 = -static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(10))) - 10.0;
            policy_y_784 = 12.0f;
            policy_scale_788 = 0.5f;
            set_action(703);
            policy_counter_76a = 2;
            return;
        }
        if (policy_counter_76a == 2) {
            if (other_fighter_170->value_174 > 0) {
                if (current_action == 700 || current_action == 0) {
                    face_opponent_and_flip_horizontal_velocity();
                    if (static_cast<unsigned int>(selector_random_roll(100)) < 50)
                        set_action(730);
                    else
                        set_action(732);
                    policy_counter_76a = 3;
                    return;
                }
            } else {
                policy_counter_76a = 1;
            }
        }
        if (policy_counter_76a == 3 && other_fighter_170->value_174 > 0 &&
            (current_action == 700 || current_action == 0)) {
            if (position_x > 640.0f) facing = -1;
            else facing = 1;
            policy_x_780 = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(5))) + 5.0;
            policy_y_784 = 12.5f;
            policy_scale_788 = 0.4f;
            set_action(702);
            policy_counter_76a = 2;
            return;
        }
        if (policy_counter_76a == 4 && other_fighter_170->value_174 > 0 &&
            (current_action == 700 || current_action == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            if (static_cast<unsigned int>(selector_random_roll(100)) < 50)
                set_action(730);
            else
                set_action(732);
            policy_counter_76a = 3;
        }
        return;
    }

    case 248:
    case 249:
    case 250:
    case 251:
    case 252:
    case 253:
    case 254:
    case 255:
        if (current_action == 700)
            set_action(0);
        update_cpu_action_policy();
        return;

    default:
        return;
    }
}

} // namespace th105
