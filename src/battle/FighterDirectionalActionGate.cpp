#include <stddef.h>

namespace th105 {

struct FighterDirectionalActionGateView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void set_action(int action);

    unsigned char unknown_004[0x100];
    signed char facing;
    unsigned char unknown_105[0x7b];
    int collision_result;
    unsigned char unknown_184[0x32e];
    unsigned short weather_seal_time;
    unsigned char unknown_4b4[0x04];
    int weather;
    unsigned char unknown_4bc[0x1f8];
    int input_horizontal;
    int input_vertical;

    unsigned char try_dispatch_directional_action_208_210(int option);
};

typedef char FighterDirectionalActionGate_facing_offset[
    offsetof(FighterDirectionalActionGateView, facing) == 0x104 ? 1 : -1];
typedef char FighterDirectionalActionGate_mode_offset[
    offsetof(FighterDirectionalActionGateView, collision_result) == 0x180 ? 1 : -1];
typedef char FighterDirectionalActionGate_gate_offset[
    offsetof(FighterDirectionalActionGateView, weather_seal_time) == 0x4b2 ? 1 : -1];
typedef char FighterDirectionalActionGate_state_offset[
    offsetof(FighterDirectionalActionGateView, weather) == 0x4b8 ? 1 : -1];
typedef char FighterDirectionalActionGate_horizontal_offset[
    offsetof(FighterDirectionalActionGateView, input_horizontal) == 0x6b4 ? 1 : -1];
typedef char FighterDirectionalActionGate_vertical_offset[
    offsetof(FighterDirectionalActionGateView, input_vertical) == 0x6b8 ? 1 : -1];

unsigned char FighterDirectionalActionGateView::try_dispatch_directional_action_208_210(
    int option)
{
    if (weather != 10 || weather_seal_time != 0)
        return 0;

    const int action_mode = collision_result;
    if ((!action_mode || option) &&
        ((action_mode != 1 && action_mode != 7 && action_mode != 9) || option != 1))
        return 0;

    if (input_vertical < 0 &&
        static_cast<int>(facing) * input_horizontal > 0) {
        set_action(209);
        return 1;
    }
    if (input_vertical < 0 &&
        static_cast<int>(facing) * input_horizontal < 0) {
        set_action(210);
        return 1;
    }
    if (input_vertical < 0 && input_horizontal == 0) {
        set_action(208);
        return 1;
    }
    return 0;
}

} // namespace th105
