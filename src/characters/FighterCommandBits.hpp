#pragma once

namespace th105 {

// Character::primary_command_flags. The two tap directions are absolute;
// the high-jump diagonals are relative to facing.
enum FighterMovementCommand {
    COMMAND_DOUBLE_TAP_RIGHT = 0x01,
    COMMAND_DOUBLE_TAP_LEFT = 0x02,
    COMMAND_HIGH_JUMP_NEUTRAL = 0x04,
    COMMAND_HIGH_JUMP_BACK = 0x08,
    COMMAND_HIGH_JUMP_FORWARD = 0x10,
    COMMAND_DOUBLE_D = 0x20 // Two D press samples in the 15-sample command window.
};

// Actions every fighter shares, as the movement and landing code selects them.
enum FighterStanceAction {
    FighterStand = 0,
    FighterCrouchDown = 1,
    FighterCrouch = 2,
    FighterStandUp = 3,
    FighterWalkForward = 4,
    FighterWalkBackward = 5,
    FighterNeutralJump = 6,
    FighterForwardJump = 7,
    FighterBackwardJump = 8,
    FighterFall = 9,
    FighterLand = 10
};

enum FighterGroundDashAction {
    FighterGroundDashForward = 200,
    FighterGroundDashBack = 201,
    FighterGroundDashForwardBrake = 204
};

enum FighterAirMovementAction {
    FighterAirDashForward = 202,
    FighterAirDashBack = 203,
    FighterFlight = 214
};

enum { StandardAirMovementLimit = 2 };

enum FighterBorderEscapeAction {
    FighterBorderEscapeJump = 220,
    FighterBorderEscapeJumpForward = 221,
    FighterBorderEscapeJumpBack = 222,
    FighterGroundBorderEscapeForward = 223,
    FighterGroundBorderEscapeBack = 224,
    FighterAirBorderEscapeBack = 225,
    FighterAirBorderEscapeForward = 226
};

// Character::secondary_command_flags. Each motion has four consecutive
// bits, one per A/B/C/D match. N stands for neutral in the pattern.
enum FighterMotionCommand {
    COMMAND_236_A = 0x00000001, COMMAND_236_B = 0x00000002,
    COMMAND_236_C = 0x00000004, COMMAND_236_D = 0x00000008,
    COMMAND_214_A = 0x00000010, COMMAND_214_B = 0x00000020,
    COMMAND_214_C = 0x00000040, COMMAND_214_D = 0x00000080,
    COMMAND_623_A = 0x00000100, COMMAND_623_B = 0x00000200,
    COMMAND_623_C = 0x00000400, COMMAND_623_D = 0x00000800,
    COMMAND_421_A = 0x00001000, COMMAND_421_B = 0x00002000,
    COMMAND_421_C = 0x00004000, COMMAND_421_D = 0x00008000,
    COMMAND_412_A = 0x00010000, COMMAND_412_B = 0x00020000,
    COMMAND_412_C = 0x00040000, COMMAND_412_D = 0x00080000,
    COMMAND_4136_A = 0x00100000, COMMAND_4136_B = 0x00200000,
    COMMAND_4136_C = 0x00400000, COMMAND_4136_D = 0x00800000,
    COMMAND_6314_A = 0x01000000, COMMAND_6314_B = 0x02000000,
    COMMAND_6314_C = 0x04000000, COMMAND_6314_D = 0x08000000,
    COMMAND_2N2_A = 0x10000000, COMMAND_2N2_B = 0x20000000,
    COMMAND_2N2_C = 0x40000000, COMMAND_2N2_D = 0x80000000u
};

// The input policies check this range before testing individual motion bits.
// Inside it the secondary word is a direct action request, not a mask.
enum FighterActionRequestRange {
    FIGHTER_ACTION_REQUEST_FIRST = 700,
    FIGHTER_ACTION_REQUEST_END = 800
};

} // namespace th105
