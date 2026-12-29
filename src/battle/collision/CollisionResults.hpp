#pragma once

namespace th105 {

// Codes stored in AttackObjectState::collision_result. The slot is an
// unsigned 32-bit value; not every producer uses every code.
enum CollisionResult {
    CollisionNone = 0,
    // The hit-reaction branch records a confirm. Some actions grant the
    // same confirm when they release an attack, without hitting anyone.
    CollisionHitConfirm = 1,
    CollisionGuardContact = 2,
    CollisionReversalContact = 3,
    CollisionClashInterrupted = 4,
    CollisionClashOverpowered = 5,
    CollisionGrazed = 6,
    CollisionHitBelowReactionThreshold = 7,
    CollisionClashResisted = 8,
    CollisionHitObject = 9
};

} // namespace th105
