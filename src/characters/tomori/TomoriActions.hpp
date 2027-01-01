#pragma once

// Kagenui Tomori, a shadow-play puppet: the sixteenth fighter, not part of the
// original game. scripts/tomori/make.py writes the matching .pat file.

enum { CharacterTomori = 15 }; // the cell the original used for a random choice

// Entries in Character::skill_levels, one per skill card.
enum TomoriSkillLevel {
    TomoriLevelFox = 0,
    TomoriLevelBird = 1,
    TomoriLevelLamp = 2,
    TomoriLevelSwap = 3
};

// The stronger version follows the lighter one.
enum TomoriAction {
    TomoriFox = 500,
    TomoriBird = 505,
    TomoriAirBird = 507,
    TomoriSetLamp = 510,
    TomoriTossLamp = 511,
    TomoriAirSetLamp = 512,
    TomoriAirTossLamp = 513,
    TomoriSwap = 515,
    TomoriAirSwap = 517,
    TomoriNeedle = 520,
    TomoriAirNeedle = 522,
    TomoriBlackout = 530,
    TomoriSpellCarousel = 600,
    TomoriSpellParade = 601,
    TomoriSpellYesterday = 602,
    TomoriSpellCurtain = 603
};

enum TomoriCard {
    TomoriCardCarousel = 200,
    TomoriCardParade = 201,
    TomoriCardYesterday = 202,
    TomoriCardCurtain = 203
};

// Objects. Sequences are noted where an action has several.
enum TomoriObjectAction {
    TomoriObjectButterfly = 800, // hers, the shadow's
    TomoriObjectFlower = 801,    // hers, the shadow's
    TomoriObjectLamp = 802,      // lit, out
    TomoriObjectGlow = 803,
    TomoriObjectShadow = 810,
    TomoriObjectOpponentShadow = 811,
    TomoriObjectPin = 812,
    TomoriObjectFox = 815,  // light run, bite; heavy run, bite
    TomoriObjectBird = 816, // light, heavy
    TomoriObjectNeedle = 817,
    TomoriObjectBurst = 818,    // harmless, exploding
    TomoriObjectDarkness = 819, // over the picture, over the stage
    TomoriObjectScrap = 820,
    TomoriObjectRing = 821,
    TomoriObjectSpark = 822,
    TomoriObjectRider = 850,
    TomoriObjectYoukai = 852, // five of them, then the skull
    TomoriObjectYesterday = 854,
    TomoriObjectCurtain = 856, // left, right
    TomoriObjectCurtainFall = 857
};

enum TomoriSound {
    TomoriSoundButterfly,
    TomoriSoundFlower,
    TomoriSoundLampSet,
    TomoriSoundLampLit,
    TomoriSoundBite,
    TomoriSoundWings,
    TomoriSoundSwap,
    TomoriSoundNeedle,
    TomoriSoundPinned,
    TomoriSoundBlackout,
    TomoriSoundCard,
    TomoriSoundBurst,
    TomoriSoundLampOut,
    TomoriSoundParade,
    TomoriSoundCurtain
};
