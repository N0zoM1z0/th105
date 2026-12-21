#pragma once

namespace th105 {

// Codes stored in AttackObjectState::collision_result. The slot is an
// unsigned 32-bit value; not every producer uses every code.
enum CollisionResult {
    CollisionReversalContact = 3,
    CollisionClashInterrupted = 4,
    CollisionClashOverpowered = 5,
    CollisionClashResisted = 8
};

} // namespace th105
