#include <stddef.h>
#include "battle/Collision.hpp"
#include "battle/SpellRuntime.hpp"

namespace th105 {

int __cdecl selector_random_roll(int limit);

struct MarisaControlPeerView {
    unsigned char unknown_000[0x174];
    short health;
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
    MarisaControlPeerView *opponent;
    unsigned char unknown_174[0x3e6];
    signed char hand_count;
    signed char hand_size;
    FighterSequenceController sequence_controller_55c;
    unsigned char unknown_570[0x144];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    int input_ab;
    int input_bc;
    unsigned char unknown_6d4[0x50];
    int primary_command_flags;
    int secondary_command_flags;
    unsigned char unknown_72c[0x38];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char unknown_76e[0x12];
    float policy_x;
    float policy_y;
    float policy_scale;
};

typedef char MarisaControl_action_offset[
    offsetof(MarisaControlModeView, current_action) == 0x13c ? 1 : -1];
typedef char MarisaControl_sequence_offset[
    offsetof(MarisaControlModeView, sequence_controller_55c) == 0x55c ? 1 : -1];
typedef char MarisaControl_policy_offset[
    offsetof(MarisaControlModeView, control_word_0) == 0x764 ? 1 : -1];

void MarisaControlModeView::update_control_mode()
{
    --control_delay;
    primary_command_flags = 0;
    secondary_command_flags = 0;
    input_horizontal = 0;
    input_vertical = 0;
    input_a = 0;
    input_b = 0;
    input_c = 0;
    input_d = 0;
    input_ab = 0;
    input_bc = 0;

    if (current_action > 49 && current_action < 150) {
        control_step = 0;
        control_phase = 0;
        control_word_1 = 0;
        control_delay = 0;
        control_word_0 = 0;
    }
    if (current_action <= 199) {
        control_step = 0;
        control_word_0 = 0;
    }

    if (hand_count < 1)
        return;

    const short record_id = sequence_controller_55c.entry_at_checked(0)->record_id_00;
    switch (record_id) {
    case 0:
    case 1:
    case 2:
    case 3: {
        if (control_phase == 0) {
            if (current_action == 700 || current_action == 0) {
                set_action(770);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && opponent->health > 0 &&
            (current_action == 700 || current_action == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = -static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(10))) - 10.0;
            policy_y = 12.0f;
            policy_scale = 0.5f;
            set_action(703);
            control_phase = 2;
            return;
        }
        if (control_phase == 2) {
            if (opponent->health > 0) {
                if (current_action == 700 || current_action == 0) {
                    set_action(710);
                    control_phase = 3;
                    if (static_cast<unsigned int>(selector_random_roll(100)) < 50)
                        control_phase = 4;
                    return;
                }
            } else {
                control_phase = 1;
            }
        }
        if (control_phase == 3 && opponent->health > 0 &&
            (current_action == 700 || current_action == 0)) {
            if (position_x > 640.0f) facing = -1;
            else facing = 1;
            policy_x = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(10))) + 10.0;
            policy_y = 12.5f;
            policy_scale = 0.4f;
            set_action(702);
            control_phase = 2;
            return;
        }
        if (control_phase == 4 && opponent->health > 0 &&
            (current_action == 700 || current_action == 0)) {
            set_action(711);
            control_phase = 3;
        }
        return;
    }

    case 4:
    case 5:
    case 6:
    case 7: {
        if (control_phase == 0) {
            if (current_action == 700 || current_action == 0) {
                set_action(770);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && (current_action == 700 || current_action == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(720);
            control_phase = 2;
            return;
        }
        if (control_phase == 2 && current_action == 720 && sequence_index == 4) {
            control_phase = 3;
            return;
        }
        if (control_phase == 3 && current_action == 720 && sequence_index == 4 &&
            control_delay <= 0) {
            control_phase = static_cast<short>(
                static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(3))) + 4.0);
            set_sequence(control_phase + 1);
            if (control_phase == 4)
                control_delay = 80;
            if (control_phase == 5)
                control_delay = 150;
            if (control_phase == 6)
                control_delay = 240;
        }
        if (control_phase == 4 && current_action == 720 && sequence_index == 5 &&
            control_delay <= 0) {
            control_phase = 7;
            set_sequence(4);
            control_delay = 80;
        }
        if (control_phase == 5 && current_action == 720 && sequence_index == 6 &&
            control_delay <= 0) {
            control_phase = 7;
            set_sequence(4);
            control_delay = 80;
        }
        if (control_phase == 6 && current_action == 720 && sequence_index == 7 &&
            control_delay <= 0) {
            control_phase = 7;
            set_sequence(4);
            control_delay = 80;
        }
        if (control_phase == 7 && current_action == 720 && sequence_index == 4 &&
            control_delay <= 0) {
            control_phase = 3;
            set_sequence(2);
            control_delay = 30;
        }
        return;
    }

    case 8:
    case 9:
    case 10:
    case 11: {
        if (control_phase == 0) {
            if (current_action == 700 || current_action == 0) {
                set_action(770);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && opponent->health > 0 &&
            (current_action == 700 || current_action == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = -static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(10))) - 10.0;
            policy_y = 12.0f;
            policy_scale = 0.5f;
            set_action(703);
            control_phase = 2;
            return;
        }
        if (control_phase == 2) {
            if (opponent->health > 0) {
                if (current_action == 700 || current_action == 0) {
                    face_opponent_and_flip_horizontal_velocity();
                    if (static_cast<unsigned int>(selector_random_roll(100)) < 50)
                        set_action(730);
                    else
                        set_action(732);
                    control_phase = 3;
                    return;
                }
            } else {
                control_phase = 1;
            }
        }
        if (control_phase == 3 && opponent->health > 0 &&
            (current_action == 700 || current_action == 0)) {
            if (position_x > 640.0f) facing = -1;
            else facing = 1;
            policy_x = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(5))) + 5.0;
            policy_y = 12.5f;
            policy_scale = 0.4f;
            set_action(702);
            control_phase = 2;
            return;
        }
        if (control_phase == 4 && opponent->health > 0 &&
            (current_action == 700 || current_action == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            if (static_cast<unsigned int>(selector_random_roll(100)) < 50)
                set_action(730);
            else
                set_action(732);
            control_phase = 3;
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
