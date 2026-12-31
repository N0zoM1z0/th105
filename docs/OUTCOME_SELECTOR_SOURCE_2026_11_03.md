# Fighter outcome selector source, 2026-11-03

> [!NOTE]
> **Status update (2026-12-31):** `Character_select_guard_outcome`
> (`0x0045E120`, 620 bytes) is exact in `exact-first-outcome-selector`. The
> note below keeps the results and names of its own date.

The existing fighter outcome-selector source is now tracked individually. Native `0x45E120` spans 620 bytes, SHA-256 `5a84fe2d72fc87b44efa204195345867c9c95be0a8a46c38b20709d907dc6feb`, with 185 decoded instructions and eight `RET 4` exits. Freshly exact battle outcome A and dispatcher call it at `0x46D4CB` and `0x46D849`.

The source selects reaction outcomes from the observed low-byte attack flags, current frame flags, fighter state, practice settings, random policy and relative position. Source and field names describe the recovered behavior, not known original spelling.

The separate public `exact-first-outcome-selector` unit compiles to 610 bytes
against native 620, with first mismatch at offset 20 from a register-allocation
choice. It remains nonexact; the ten-byte size difference is not a count of byte
mismatches. No forced register, partial-byte or exact credit was added. The existing
exact sibling/dispatcher unit remains separate and passes.

## Random-roll comparison, 2026-11-06

At `0x45E286` and `0x45E297`, the native selector branches on the unsigned result of the random roll against 95 and 70, respectively (`jae`). The source now expresses both comparisons as unsigned; the candidate compiler emits the corresponding unsigned branch, though its two paths still share a compare tail unlike the original. The ordinary random helper with a limit of 100 produces a nonnegative result, so a gameplay change is not claimed. The full candidate remains 610 bytes against 620, first mismatch +20, and is not exact.
