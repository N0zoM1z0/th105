#include <stddef.h>
#include "battle/SharedEventState.hpp"
#include "battle/EventSubobject130.hpp"

// Narrow 1.06a source view for Iku's event bridge. Current target access widths,
// two independent spawn temporaries, and unused-this helper ABIs define this view.

namespace th105 {


class IkuEventView {
public:
    virtual ~IkuEventView();
    virtual void virtual_slot_04();
    virtual void set_action(int action_id);
    virtual void set_sequence(int sequence_id);

    unsigned char handle_event_bridge(int event_code);
    char set_shared_second_target(char enabled, float target);
    void zero_velocity_acceleration();
    int spawn_owned_object_via_manager(
        int object_id, float x, float y, int direction,
        int arg5, int arg6, int arg7);

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float acceleration_x;
    float acceleration_y;
    signed char facing;
    unsigned char unknown_105[0x0b];
    unsigned char color_blue;
    unsigned char color_green;
    unsigned char color_red;
    unsigned char unknown_113[0x1d];
    EventSubobject130 event_subobject_130;
    short current_action;
    unsigned char unknown_13e[0x32];
    IkuEventView *opponent;
    unsigned char unknown_174[0x5bc];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_73a[2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    unsigned char unknown_74c[0x0d];
    unsigned char seal_aura_active;
    unsigned char unknown_75a[2];
    int seal_aura_period;
    int seal_aura_duration;
    unsigned char unknown_764[0x0c];
    short control_word_2;
    unsigned char unknown_772[0x40];
    short word_7b2;
    float float_7b4;
};

typedef char Iku_state_offset[offsetof(IkuEventView, current_action) == 0x13c ? 1 : -1];
typedef char Iku_counter_offset[offsetof(IkuEventView, work_short_0) == 0x730 ? 1 : -1];
typedef char Iku_float_73c_offset[offsetof(IkuEventView, work_float_0) == 0x73c ? 1 : -1];
typedef char Iku_word_770_offset[offsetof(IkuEventView, control_word_2) == 0x770 ? 1 : -1];
typedef char Iku_word_7b2_offset[offsetof(IkuEventView, word_7b2) == 0x7b2 ? 1 : -1];

unsigned char IkuEventView::handle_event_bridge(int event_code)
{
    float spawn_999_words[3];
    float spawn_995_words[3];
    switch (event_code) {
    case 1:
        position_x = 100.0f;
        work_short_0 = 640;
        work_short_1 = 0;
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        set_shared_second_target(1, static_cast<float>(work_short_0));
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return false;
    case 2:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        set_shared_second_target(1, static_cast<float>(work_short_0));
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        work_short_0 -= 5;
        if (work_short_0 <= 0) {
            ++work_short_1;
            work_short_0 = 0;
            if (work_short_1 >= 60)
                return false;
        }
        return true;
    case 3:
        g_shared_event_state.set_target_20_enabled_2c(0, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(0, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(0, 1.0f);
        return false;
    case 4:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        return false;
    case 5:
        position_x = 0.0f;
        position_y = 0.0f;
        zero_velocity_acceleration();
        set_action(0);
        return false;
    case 6:
        set_action(790);
        set_sequence(2);
        position_x = 480.0f;
        position_y = 800.0f;
        velocity_x = 0.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.25f;
        return false;
    case 7:
    case 51:
        return current_action != 0;
    case 8:
        set_action(139);
        spawn_999_words[0] = 0.0f;
        spawn_999_words[1] = 0.0f;
        spawn_999_words[2] = 0.0f;
        spawn_owned_object_via_manager(999, position_x, position_y, 1, 1,
            reinterpret_cast<int>(spawn_999_words), 3);
        return false;
    case 9:
        position_x = 100.0f;
        position_y = 2.0f;
        facing = 1;
        velocity_x = 6.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.5f;
        set_action(797);
        return false;
    case 11:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return false;
    case 50:
        position_x = 70.0f;
        position_y = 160.0f;
        set_action(797);
        return false;
    case 101:
        position_x = 1210.0f;
        position_y = 160.0f;
        set_action(798);
        return false;
    case 102:
    case 106:
    case 111:
        return current_action != 700;
    case 103:
        event_subobject_130.announce_weather(13);
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 180;
        return false;
    case 105: {
        IkuEventView *const other = opponent;
        position_y = 960.0f;
        position_x = other->position_x + 250 * static_cast<signed char>(other->facing);
        facing = static_cast<signed char>(-other->facing);
        set_action(795);
        return false;
    }
    case 110:
        set_action(796);
        return false;
    case 113:
        event_subobject_130.announce_weather(13);
        return false;
    case 130:
        position_x = 800.0f;
        color_red = 32;
        color_green = 32;
        position_y = 640.0f;
        color_blue = 32;
        work_float_1 = 100.0f;
        work_short_0 = 0;
        set_action(780);
        return false;
    case 131:
        work_short_0 = 1;
        return false;
    case 132:
        work_short_0 = 3;
        return false;
    case 133:
        event_subobject_130.announce_weather(16);
        return false;
    case 134:
        set_action(781);
        spawn_995_words[0] = 0.0f;
        spawn_995_words[1] = 0.0f;
        spawn_995_words[2] = 0.0f;
        word_7b2 = 32;
        spawn_owned_object_via_manager(995, 0.0f, 0.0f, 1, 1,
            reinterpret_cast<int>(spawn_995_words), 3);
        return false;
    case 135:
        set_action(781);
        set_sequence(1);
        return false;
    case 138:
        position_x = 0.0f;
        set_action(0);
        work_float_0 = 0.0f;
        work_float_1 = 100.0f;
        work_float_2 = 800.0f;
        work_float_3 = 0.0f;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_short_4 = 700;
        control_word_2 = 255;
        event_subobject_130.announce_weather(13);
        float_7b4 = 300.0f;
        event_subobject_130.set_global_pair(0.0f, 300.0f);
        return false;
    case 139:
        position_x = 1280.0f;
        set_action(700);
        work_float_0 = 0.0f;
        work_float_1 = 100.0f;
        work_float_2 = 800.0f;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_short_4 = 700;
        control_word_2 = 255;
        event_subobject_130.announce_weather(13);
        float_7b4 = 300.0f;
        event_subobject_130.set_global_pair(0.0f, 300.0f);
        return false;
    }
    return true;
}
}
