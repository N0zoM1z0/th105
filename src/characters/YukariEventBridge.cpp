#include <stddef.h>
#include "battle/SharedEventState.hpp"
#include "battle/EventSubobject130.hpp"

namespace th105 {

class YukariEventView {
public:
    virtual ~YukariEventView();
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
    unsigned char unknown_105[0x2b];
    EventSubobject130 event_subobject_130;
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x30];
    YukariEventView *other_fighter_170;
    unsigned char unknown_174[0x5bc];
    short event_counter_730;
    short event_timer_732;
    unsigned char unknown_734[0x25];
    unsigned char event_flag_759;
    unsigned char unknown_75a[2];
    int event_value_75c;
    int event_value_760;
};

typedef char YukariEventView_state_offset[
    offsetof(YukariEventView, current_action) == 0x13c ? 1 : -1];
typedef char YukariEventView_sequence_offset[
    offsetof(YukariEventView, sequence_index) == 0x13e ? 1 : -1];
typedef char YukariEventView_other_offset[
    offsetof(YukariEventView, other_fighter_170) == 0x170 ? 1 : -1];
typedef char YukariEventView_event_counter_offset[
    offsetof(YukariEventView, event_counter_730) == 0x730 ? 1 : -1];

unsigned char YukariEventView::handle_event_bridge(int event_code)
{
    switch (event_code) {
    case 1:
        position_x = 100.0f;
        event_counter_730 = 640;
        event_timer_732 = 0;
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        set_shared_second_target(1, static_cast<float>(event_counter_730));
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return false;
    case 2:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        set_shared_second_target(1, static_cast<float>(event_counter_730));
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        event_counter_730 -= 5;
        if (event_counter_730 <= 0) {
            ++event_timer_732;
            event_counter_730 = 0;
            if (event_timer_732 >= 60)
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
    case 8: {
        set_action(139);
        float copied_words[3] = {0.0f, 0.0f, 0.0f};
        spawn_owned_object_via_manager(
            999, position_x, position_y, 1, 1,
            reinterpret_cast<int>(copied_words), 3);
        return false;
    }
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
        position_x = 240.0f;
        position_y = 0.0f;
        facing = 1;
        set_action(797);
        return false;
    case 101:
        position_x = 960.0f;
        position_y = 0.0f;
        facing = -1;
        set_action(798);
        return false;
    case 102:
    case 106:
    case 111:
    case 121:
        return current_action != 700;
    case 103:
        event_subobject_130.announce_weather(8);
        event_flag_759 = 1;
        event_value_75c = 0;
        event_value_760 = 180;
        return false;
    case 104:
        event_subobject_130.announce_weather(0);
        return false;
    case 105: {
        YukariEventView *const other = other_fighter_170;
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
        event_subobject_130.announce_weather(8);
        return false;
    case 120:
        set_action(796);
        position_x = 100.0f;
        facing = 1;
        position_y = 0.0f;
        velocity_x = 7.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.30000001f;
        return false;
    case 155:
        set_action(794);
        return false;
    case 156:
        if (current_action == 794 && sequence_index == 1)
            return false;
        if (current_action != 794)
            return false;
        break;
    }
    return true;
}

} // namespace th105
