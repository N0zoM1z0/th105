#pragma once

namespace th105 {

// Results shared by the clash resolver and roster object updates. The
// collision-result slot remains an unsigned 32-bit value; it also
// carries outcomes from fighter hits, guard, graze and direct object damage.
enum ObjectClashResult {
    CollisionClashInterrupted = 4,
    CollisionClashOverpowered = 5,
    CollisionClashResisted = 8
};

} // namespace th105
