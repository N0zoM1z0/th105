#include <stddef.h>
#include "battle/SharedEventState.hpp"
#include "battle/EventSubobject130.hpp"

// Narrow 1.06a source view for Sakuya's event bridge. The layout contains only
// fields and virtual slots directly established by current target control flow.

namespace th105 {



class SakuyaEventView {
public:
    virtual ~SakuyaEventView();
    virtual void virtual_slot_04();
    virtual void set_action(int action_id);
    virtual void set_sequence(int sequence_id);

    unsigned char handle_event_bridge(int event_code);
    void zero_velocity_acceleration();
    int spawn_owned_object_via_manager(
        int object_id,
        float x,
        float y,
        int direction,
        int arg5,
        int arg6,
        int arg7);

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float acceleration_x;
    float acceleration_y;
    unsigned char facing;
    unsigned char unknown_105[0x2b];
    EventSubobject130 event_subobject_130;
    short current_action;
    unsigned char unknown_13e[0x32];
    SakuyaEventView *other_fighter_170;
    unsigned char unknown_174[0x5bc];
    short event_counter_730;
    short event_timer_732;
    unsigned char unknown_734[0x25];
    unsigned char event_flag_759;
    unsigned char unknown_75a[2];
    int event_value_75c;
    int event_value_760;
};

typedef char SakuyaEvent_state_offset[
    offsetof(SakuyaEventView, current_action) == 0x13c ? 1 : -1];
typedef char SakuyaEvent_other_offset[
    offsetof(SakuyaEventView, other_fighter_170) == 0x170 ? 1 : -1];
typedef char SakuyaEvent_counter_offset[
    offsetof(SakuyaEventView, event_counter_730) == 0x730 ? 1 : -1];
typedef char SakuyaEvent_flag_offset[
    offsetof(SakuyaEventView, event_flag_759) == 0x759 ? 1 : -1];

unsigned char SakuyaEventView::handle_event_bridge(int event_code)
{
    switch (event_code) {
    case 1:
        event_counter_730 = 640;
        position_x = 100.0f;
        event_timer_732 = 0;
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return 0;

    case 2:
    case 11:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return 0;

    case 3:
        g_shared_event_state.set_target_20_enabled_2c(0, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(0, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(0, 1.0f);
        return 0;

    case 4:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        return 0;

    case 5:
        position_x = 0.0f;
        position_y = 0.0f;
        zero_velocity_acceleration();
        set_action(0);
        return 0;

    case 6:
        set_action(790);
        set_sequence(2);
        position_x = 480.0f;
        position_y = 800.0f;
        velocity_x = 0.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.25f;
        return 0;

    case 7:
    case 51:
        return current_action != 0;

    case 8: {
        set_action(139);
        float copied_words[3] = {0.0f, 0.0f, 0.0f};
        spawn_owned_object_via_manager(
            999, position_x, position_y, 1, 1,
            reinterpret_cast<int>(copied_words), 3);
        return 0;
    }

    case 9:
        set_action(795);
        position_x = 70.0f;
        position_y = 240.0f;
        zero_velocity_acceleration();
        velocity_x = 15.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.5f;
        return 0;

    case 50:
        set_action(797);
        position_x = 70.0f;
        position_y = 240.0f;
        zero_velocity_acceleration();
        velocity_x = 15.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.5f;
        return 0;

    case 101:
        position_x = 800.0f;
        position_y = 0.0f;
        set_action(798);
        return 0;

    case 102:
    case 106:
    case 111:
    case 121:
        return current_action != 700;

    case 103:
        event_subobject_130.announce_weather(2);
        event_flag_759 = 1;
        event_value_75c = 0;
        event_value_760 = 180;
        return 0;

    case 105: {
        SakuyaEventView *const other = other_fighter_170;
        position_y = 960.0f;
        position_x = other->position_x +
            250 * static_cast<signed char>(other->facing);
        facing = static_cast<unsigned char>(-other->facing);
        set_action(795);
        return 0;
    }

    case 110:
        goto action_796;

    case 113:
        event_subobject_130.announce_weather(2);
        return 0;

    case 120:
        facing = 1;
    action_796:
        set_action(796);
        return 0;
    }
    return 1;
}

} // namespace th105
