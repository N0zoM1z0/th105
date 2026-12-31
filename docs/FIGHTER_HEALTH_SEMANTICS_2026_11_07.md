# Fighter health in the shared update

> [!NOTE]
> **Status update (2026-12-31):** `Character_initialize_battle_state`
> (`0x00460200`, 1,247 bytes) is exact in `exact-first-fighter-battle-reset`;
> `CBattleManagerBase_resolve_general_attack_hit` (`0x0046BF80`, 1,579 bytes)
> is exact in `exact-first-general-hit-resolver`;
> `StoryOpponentPanel_update_story` (`0x00471930`, 323 bytes) is exact in
> `exact-first-story-info-update`. The note below keeps the results and names
> of its own date.

The `CharacterEx` shared update at `0x476D10` uses the signed 16-bit fields at `+0x174` and `+0x176` as current and maximum health. The `0x460200` battle initialization sets both to 10000 by default, the attack resolver at `0x46BF80` subtracts hit quantity and clamps the current field at zero, and the story gauge update at `0x471930` smooths its displayed health toward that field using the maximum. These latter three are target-backed source views but remain nonexact; their evidence does not confer exactness on them or establish historical field names.

The exact shared update now names these two fields `health_174` and `max_health_176` and names the captured initial value `health`. In this function the snapshot determines the zero-health gates; a later active recovery path adds four to the live field and caps it at the maximum. Keeping the snapshot distinct matters for control flow. The separately compiled 1,608-byte `0x476D10` body still matches the target in full. This naming applies to the fighter view; objects sharing an offset are not automatically asserted to have identical semantics.

## Shared fighter view

The same names now appear on the shared `Fighter` view and its direct consumers, including initialization, hit calculation, outcome paths, UI gauge updates and practice policy. The separate `CollisionObject::value_174` remains unchanged: equal offsets alone do not prove the same field meaning. Spell-sequence code can change the fighter's maximum, so this field should not be assumed constant throughout a match.

Nineteen affected match units were rebuilt and compared; all 18 functions already recorded exact within those units remain exact. Other selected functions were already nonexact or blocked and are not promoted. The changed shared header's two pinned lifetime-origin proofs and the generated fighter-input deque proof were also rebuilt and passed; their classifications did not change.
