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

// Lying down after a knockdown, then getting up with or without a roll.
enum FighterDownAction {
    FighterKnockedDown = 98,
    FighterDefeated = 99,
    FighterGetUpForward = 197,
    FighterGetUpBack = 198,
    FighterGetUp = 199
};

enum FighterHighJumpAction {
    FighterHighJumpNeutral = 208,
    FighterHighJumpForward = 209,
    FighterHighJumpBack = 210,
    FighterDashHighJump = 211,
    FighterDashHighJumpForward = 212,
    FighterFlightLanding = 215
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

// Normal attacks in numpad notation: A is melee, B and C are the shots.
enum FighterNormalAttack {
    FighterAttackA = 300,
    FighterAttackFarA = 301,
    FighterAttack6A = 302,
    FighterAttack2A = 303,
    FighterAttack3A = 304,
    FighterDashAttackA = 305,
    FighterAirAttackA = 306,
    FighterAirAttack6A = 307,
    FighterAirAttack2A = 308,
    FighterAirAttack8A = 309,
    // Every fighter falls with repeating hits; no input policy selects it.
    FighterAirDiveAttack = 310,
    FighterAttackAA = 320,
    FighterAttackAAA = 321,
    FighterAttackAAAA = 322,
    FighterShotB = 400,
    FighterShot6B = 401,
    FighterShot2B = 402,
    FighterAirShotB = 404,
    FighterAirShot6B = 405,
    FighterAirShot2B = 406,
    FighterShot4B = 407,
    FighterDashShotB = 408,
    FighterAirShot4B = 409,
    FighterShotC = 410,
    FighterShot6C = 411,
    FighterShot2C = 412,
    FighterAirShotC = 414,
    FighterAirShot6C = 415,
    FighterAirShot2C = 416,
    FighterDashShotC = 418
};

// A skill action adds one of these to its variant's base number. The follow-up
// has no command; the skill's own action continues into it.
enum FighterSkillForm {
    SkillStrong = 1,
    SkillAirborne = 2,
    SkillAirborneStrong = 3,
    SkillFollowUp = 4
};

// Each command slot spans 20 skill actions.
enum FighterSkillSlotRange {
    FighterSkillSlot1Last = 519,
    FighterSkillSlot2First = 520,
    FighterSkillSlot2Last = 539,
    FighterSkillSlot3First = 540,
    FighterSkillSlot3Last = 559,
    FighterSkillSlot4First = 560,
    FighterSkillSlot4Last = 579,
    FighterSkillSlot5First = 580,
    FighterSkillSlot6First = 600
};

enum { SpellAirborne = 50 };

// Story-mode opponents move with these actions.
// Reactions beyond the plain hit bases. Attack data picks the airborne ones;
// the common action code moves between them on wall and floor contact.
enum FighterHitAction {
    FighterAirHitHeavyFall = 72,
    FighterAirHitBlownBack = 73,
    // Counter-hit forms of 71 and 73, plus 75 from attack data.
    FighterAirHitLaunchedWallBounce = 74,
    FighterAirHitBlownBackWallBounce = 75,
    FighterWallSlam = 76,
    FighterAirHitSpinning = 77,
    FighterWallBounce = 78,
    FighterAirHitBlownBackGroundBounce = 88,
    FighterGroundBounce = 89,
    FighterGroundImpactAlternate = 96, // no code selects it
    FighterGroundImpact = 97
};
// Single-pose actions a grabbing attack gives its victim.
enum FighterHeldAction {
    FighterLastBeforeHeld = 99,
    FighterHeldDazed = 100,
    FighterHeldDoubledOver = 102,
    FighterHeldDoubledOverAlternate = 103,
    FighterHeldArmsOut = 107,
    FighterHeldLaidBack = 109,
    FighterHeldRangeLast = 111,
    FighterHeldRangeEnd = 112
};
// Variants of the guard crush and air guard motions. Only the story card
// crush has a selector in code; no attack data names the others.
enum FighterCrushVariantAction {
    FighterGroundStagger = 140,
    FighterGroundGuardCrushAlternate = 144,
    FighterStoryCardCrush = 149,
    FighterAirGuardShallow = 167
};
// Story controllers number spell patterns from 710 in steps of ten. Three
// fighters also carry code for a fourth and fifth spell they do not have.
enum FighterStoryUnusedPattern {
    FighterStoryUnusedSpell4Pattern = 740,
    FighterStoryUnusedSpell5Pattern = 750
};
// Object actions every fighter's object set shares.
enum FighterCommonObjectAction {
    // Drifting particle placed relative to its fighter.
    FighterObjectParticle = 980,
    // Follows the fighter's guard pose and fades when the guard ends.
    FighterObjectGuardBarrier = 998,
    // Moves its fighter around during story entrances and exits.
    FighterObjectStoryCarrier = 999
};
// Story records of a fourth and fifth spell some controllers still handle.
enum FighterStoryUnusedRecord {
    FighterStoryUnusedSpell4Record = 12,
    FighterStoryUnusedSpell5Record = 16
};
// Scenario event 8 starts it together with the story carrier.
enum FighterStoryEventAction { FighterStoryEvent8Action = 139 };
enum FighterStoryCommonAction {
    FighterLastBeforeStory = 699,
    FighterStoryIdle = 700,
    FighterStoryJump = 701,
    FighterStoryJumpForward = 702,
    FighterStoryJumpBack = 703,
    FighterStoryFall = 704,
    FighterStoryWalkForward = 705,
    FighterStoryWalkBackward = 706,
    FighterStoryDashForward = 707,
    FighterStoryDashBack = 708,
    FighterStoryLand = 709,
    FighterStorySpellDeclare = 770,
    FighterStoryExitPose = 789,
    FighterStoryHighLeap = 790,
    FighterStoryEntranceLeap = 795,
    FighterStoryReturnRight = 796,
    // Per-character arrivals that scenario events 50 and 101 start.
    FighterStoryEntrance = 797,
    FighterStoryAltEntrance = 798,
    FighterStoryReturnLeft = 799
};

enum BattleDifficulty {
    DifficultyEasy,
    DifficultyNormal,
    DifficultyHard,
    DifficultyLunatic,
    DifficultyCount
};

// Story records that run no spell pattern, one per difficulty.
enum StoryNoSpellRecord { StoryNoSpellFirst = 248, StoryNoSpellSecond = 252 };

// Character::secondary_command_flags. Each motion has four consecutive
// bits, one per A/B/C/D match. N stands for neutral in the pattern.
enum FighterMotionCommand {
    COMMAND_236_A = 0x00000001,
    COMMAND_236_B = 0x00000002,
    COMMAND_236_C = 0x00000004,
    COMMAND_236_D = 0x00000008,
    COMMAND_214_A = 0x00000010,
    COMMAND_214_B = 0x00000020,
    COMMAND_214_C = 0x00000040,
    COMMAND_214_D = 0x00000080,
    COMMAND_623_A = 0x00000100,
    COMMAND_623_B = 0x00000200,
    COMMAND_623_C = 0x00000400,
    COMMAND_623_D = 0x00000800,
    COMMAND_421_A = 0x00001000,
    COMMAND_421_B = 0x00002000,
    COMMAND_421_C = 0x00004000,
    COMMAND_421_D = 0x00008000,
    COMMAND_412_A = 0x00010000,
    COMMAND_412_B = 0x00020000,
    COMMAND_412_C = 0x00040000,
    COMMAND_412_D = 0x00080000,
    COMMAND_4136_A = 0x00100000,
    COMMAND_4136_B = 0x00200000,
    COMMAND_4136_C = 0x00400000,
    COMMAND_4136_D = 0x00800000,
    COMMAND_6314_A = 0x01000000,
    COMMAND_6314_B = 0x02000000,
    COMMAND_6314_C = 0x04000000,
    COMMAND_6314_D = 0x08000000,
    COMMAND_2N2_A = 0x10000000,
    COMMAND_2N2_B = 0x20000000,
    COMMAND_2N2_C = 0x40000000,
    COMMAND_2N2_D = 0x80000000u
};

// The input policies check this range before testing individual motion bits.
// Inside it the secondary word is a direct action request, not a mask.
enum FighterActionRequestRange {
    FIGHTER_ACTION_REQUEST_FIRST = 700,
    FIGHTER_ACTION_REQUEST_END = 800
};

} // namespace th105
