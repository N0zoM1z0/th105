# System-effect pool acquisition source, 2026-11-03

The native system-effect pool acquisition at `0x456B70` is 499 bytes, SHA-256 `cefb3b0d53f5882470d1b170a6d2af2e44b77588a509a46b45cbedb6b7c1c012`, with 147 decoded instructions and `RET 4`. Exact tracked-object acquisition calls it at `0x457127`; that 91-byte caller freshly replayed. The actual SystemEffectObject vtable begins at `0x6C2860`.

The source specializes the actual typed pool. Under an ordinary scoped lock it either creates a SystemEffectObject and appends its slot and generation, or reuses a free slot, updates the generation and reconstructs the object. It publishes the observed two-word handle and returns the checked slot. The guard uses normal C++ inlining rather than a forced inline directive. The current shared AnimationSpriteState constructor is bound to its independently exact native `0x421FF0`; no earlier obsolete class-name alias is used. See `SYSTEM_EFFECT_TRACKED_ACQUIRE_2026_10_29.md` for the prior private type and allocation evidence.

The public `exact-first-system-effect-pool-acquire` probe emits 498 bytes against
native 499 and first differs at offset 54 because of register allocation. Its
ordinary comparison uses the previously attested handler address; full cleanup-EH
equality is not established.

The complete instruction diff shows that most of the residual comes from the
slot and object using EBP/EDI instead of EDI/EBP. In the reuse arm this also puts
the checked list receiver in EDI instead of EBP. Using `pop_back()`, a token
reference or a signed slot leaves the body unchanged. Naming the size briefly
rotates the zero operand to EAX but does not reproduce the live registers.
The next useful test is the real acquisition caller and cleanup providers in a
closed linked unit. See `build/system-pool-work/base.txt`.
