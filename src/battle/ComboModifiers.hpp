#pragma once

namespace th105 {

// The HUD uses each set bit's index as its label slot.
enum ComboModifierSlot {
    ComboGuardCrushSlot = 2,
    ComboSkillCancelSlot = 3,
    ComboSpellCardCancelSlot = 4,
    ComboCounterHitSlot = 5,
    ComboModifierSlotCount = 6
};

enum ComboModifierMask {
    ComboGuardCrush = 1 << ComboGuardCrushSlot,
    ComboSkillCancel = 1 << ComboSkillCancelSlot,
    ComboSpellCardCancel = 1 << ComboSpellCardCancelSlot,
    ComboCounterHit = 1 << ComboCounterHitSlot
};

// A move's active PAT input window qualifies the cancel penalty.
enum { ComboCancelWindowThreshold = 10 };

} // namespace th105
