#include <stddef.h>
#include "battle/Collision.hpp"
#include "battle/SpellRuntime.hpp"

namespace th105 {

int __cdecl selector_random_roll(int limit);

struct KomachiControlPeerView {
    unsigned char unknown_000[0x174];
    short health;
};

class KomachiControlModeView {
public:
    virtual void slot_00();
    virtual void slot_04();
    virtual void set_action(int action);
    virtual void slot_0c();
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
    float position_y;
    unsigned char unknown_0f4[0x10];
    signed char facing;
    unsigned char unknown_105[0x37];
    short current_action;
    unsigned char unknown_13e[0x32];
    KomachiControlPeerView *opponent;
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
    unsigned char unknown_76e[0x0a];
    float motion_x;
    float motion_y;
    float policy_x;
    float policy_y;
    float policy_scale;
};

typedef char KomachiControl_action_offset[
    offsetof(KomachiControlModeView, current_action) == 0x13c ? 1 : -1];
typedef char KomachiControl_sequence_offset[
    offsetof(KomachiControlModeView, sequence_controller_55c) == 0x55c ? 1 : -1];
typedef char KomachiControl_policy_offset[
    offsetof(KomachiControlModeView, control_word_0) == 0x764 ? 1 : -1];
typedef char KomachiControl_motion_offset[
    offsetof(KomachiControlModeView, motion_x) == 0x778 ? 1 : -1];

void KomachiControlModeView::update_control_mode()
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

    if (hand_count >= 1) {
        const short record_id = sequence_controller_55c.entry_at_checked(0)->record_id_00;
        switch (record_id) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (control_phase == 0) {
                if (current_action == 700 || current_action == 0) {
                    set_action(770);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 && opponent->health > 0) {
                if (current_action == 700 || current_action == 0) {
                    set_action(710);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2 && opponent->health > 0) {
                if (current_action == 700 || current_action == 0) {
                    set_action(711);
                    control_phase = 3;
                    return;
                }
            }
            if (control_phase == 3) {
                if (opponent->health > 0 &&
                    (current_action == 700 || current_action == 0)) {
                    face_opponent_and_flip_horizontal_velocity();
                if (facing == 1) {
                    if (position_x < 180.0f) {
                        set_action(705);
                        motion_x = 5.0f;
                        control_delay = static_cast<short>(selector_random_roll(30) + 60);
                        return;
                    }
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x = 4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y = -4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                } else {
                    if (position_x > 1100.0f) {
                        set_action(705);
                        motion_x = 5.0f;
                        control_delay = static_cast<short>(selector_random_roll(30) + 60);
                        return;
                    }
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x = 4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y = -4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                }
                }
                if ((current_action == 705 || current_action == 706) && control_delay <= 0) {
                    control_phase = 1;
                    set_action(700);
                }
            }
            return;

        case 4:
        case 5:
        case 6:
        case 7:
            if (control_phase == 0) {
                if (current_action == 700 || current_action == 0) {
                    set_action(770);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 && opponent->health > 0) {
                if (current_action == 700 || current_action == 0) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = static_cast<float>(
                        10.0 - static_cast<float>(
                            static_cast<unsigned int>(selector_random_roll(20))));
                    policy_y = static_cast<float>(
                        static_cast<unsigned int>(selector_random_roll(4))) + 10.0f;
                    policy_scale = 0.5f;
                    set_action(701);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2 && opponent->health > 0) {
                if (current_action == 700 || current_action == 0) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(720);
                    control_phase = 1;
                }
            }
            return;

        case 8:
        case 9:
        case 10:
        case 11:
            if (control_phase == 0) {
                if (current_action == 700 || current_action == 0) {
                    set_action(770);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 && opponent->health > 0) {
                if (current_action == 700 || current_action == 0) {
                    set_action(730);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2) {
                if (opponent->health > 0 &&
                    (current_action == 700 || current_action == 0)) {
                    face_opponent_and_flip_horizontal_velocity();
                if (static_cast<unsigned int>(selector_random_roll(100)) < 50) {
                    control_phase = 1;
                    set_action(732);
                } else if (facing == 1) {
                    if (position_x < 180.0f) {
                        set_action(705);
                        motion_x = 5.0f;
                        control_delay = static_cast<short>(selector_random_roll(30) + 60);
                        return;
                    }
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x = 4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y = -4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                } else if (position_x > 1100.0f) {
                    set_action(705);
                    motion_x = 5.0f;
                    control_delay = static_cast<short>(selector_random_roll(30) + 60);
                    return;
                } else {
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x = 4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y = -4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                }
                }
                if ((current_action == 705 || current_action == 706) && control_delay <= 0) {
                    control_phase = 1;
                    set_action(700);
                }
            }
            return;

        case 12:
        case 13:
        case 14:
        case 15:
            if (control_phase == 0) {
                if (current_action == 700 || current_action == 0) {
                    set_action(770);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 && (current_action == 700 || current_action == 0)) {
                control_phase = 2;
                set_action(740);
            }
            return;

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

        case 16:
        case 17:
        case 18:
        case 19:
            if (current_action != 750)
                secondary_command_flags = 750;
            return;
        }
    }
}

} // namespace th105
