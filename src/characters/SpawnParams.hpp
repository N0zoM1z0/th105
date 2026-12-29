#pragma once

// Indices into the float words a fighter or an object passes to an object it
// spawns; the object keeps its copy in CharacterObject::spawn_params.
//
// Most objects read a launch heading, a launch speed and the sequence to start
// in from the first three words. An object that uses a word differently has a
// name for that role; the digit is the word's index. Producers and the spawned
// action's handlers use the same name. A word the action does not read keeps
// its default name.
enum SpawnParam {
    SpawnParamHeading = 0,
    SpawnParamSpeed = 1,
    SpawnParamVariant = 2,

    // Word 0
    SpawnParamAmplitude0 = 0,
    SpawnParamAngle0 = 0,
    SpawnParamDuration0 = 0,
    SpawnParamGrowth0 = 0,
    SpawnParamOffsetX0 = 0,
    SpawnParamOrdinal0 = 0,
    SpawnParamRadius0 = 0,
    SpawnParamScale0 = 0,
    SpawnParamSelector0 = 0,
    SpawnParamSpin0 = 0,
    SpawnParamTargetX0 = 0,
    SpawnParamTilt0 = 0,
    SpawnParamVariant0 = 0,
    SpawnParamVelocityX0 = 0,

    // Word 1
    SpawnParamAmplitude1 = 1,
    SpawnParamAngle1 = 1,
    SpawnParamColor1 = 1,
    SpawnParamDuration1 = 1,
    SpawnParamFrame1 = 1,
    SpawnParamGrowth1 = 1,
    SpawnParamHealth1 = 1,
    SpawnParamLimit1 = 1,
    SpawnParamOffsetY1 = 1,
    SpawnParamRadius1 = 1,
    SpawnParamScale1 = 1,
    SpawnParamSelector1 = 1,
    SpawnParamSide1 = 1,
    SpawnParamSpin1 = 1,
    SpawnParamSpread1 = 1,
    SpawnParamTargetY1 = 1,
    SpawnParamTilt1 = 1,
    SpawnParamTurn1 = 1,
    SpawnParamVelocityX1 = 1,
    SpawnParamVelocityY1 = 1,

    // Word 2
    SpawnParamOrdinal2 = 2,

    // Word 3
    SpawnParamAngle3 = 3,
    SpawnParamDelay3 = 3,
    SpawnParamDuration3 = 3,
    SpawnParamFrame3 = 3,
    SpawnParamGrowth3 = 3,
    SpawnParamHeading3 = 3,
    SpawnParamLimit3 = 3,
    SpawnParamOrdinal3 = 3,
    SpawnParamScale3 = 3,
    SpawnParamSelector3 = 3,
    SpawnParamSpin3 = 3,
    SpawnParamUnread3 = 3, // no handler of the spawned action reads it

    // Word 4
    SpawnParamDuration4 = 4,
    SpawnParamHeading4 = 4
};
