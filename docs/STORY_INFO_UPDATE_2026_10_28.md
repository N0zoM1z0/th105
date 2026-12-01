# Story InfoManager update 0x00471930

> [!NOTE]
> **Resolved (2026-12-01, commit `1bae2117`)**: `BattleInfoRecord_update_story`
> (`0x00471930`) is now **canonical exact (323/323 bytes)**. The notes below are
> kept as historical context.

Complete unselected candidate 321/native323, first+67 at 471973. No implemented
or exact ledger credit. The first 67 bytes and a trailing 201-byte window match
when the latter is shifted by two bytes; that diagnostic is not an accepted
whole-function or partial-byte claim.

The target smooths integer display health 08 upwards toward Fighter 174 and
secondary display 0C downwards toward Fighter 47C, each by signed maximum 176/120
with the corresponding clamp. When remaining 64C is nonnegative, it publishes
remaining/60.0 to story progress 10. After elapsed time exceeds 60 it increments
alpha 14 by 15 only while alpha<255, calls both color virtuals and enables the
two objects. With negative remaining time it subtracts 15 only while alpha is
nonzero, updates both colors and disables objects only once alpha becomes zero.

Byte wrapping is retained; no saturation, null guards, minimum step or recovery
was added. Alpha and object pointers are reloaded after callbacks as observed.
The two visible objects are group 60[4] and group 74[1], not the two adjacent
number-adapter receiver fields of 471A80. Record 08 is an integer story-mode
overlay of the normal-mode ratio cell; shared layouts remain unchanged.

The remaining second smoothing stage has different integer register/temporary
ownership and is two bytes shorter. Splitting the independent local scopes was
byte-neutral. std::max introduced a non-native8-byte frame; a value-returning
clamp helper changed earlier register allocation. Those controls were rejected,
and the direct ordinary branch implementation is retained. No assembly,
register forcing, dummy locals, padding or artificial ABI is used.

scripts/repo-python scripts/build.py --unit exact-first-story-info-update --compare
--json

Only this new unit was compiled; no accepted source/header or caller contract
changed. Native raw extent is 471930..471A73 exclusive, with both return paths
included in the 323-byte comparison.
