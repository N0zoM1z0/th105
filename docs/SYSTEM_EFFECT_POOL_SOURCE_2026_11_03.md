# System-effect pool acquisition source, 2026-11-03

The native system-effect pool acquisition at `0x456B70` is 499 bytes, SHA-256 `cefb3b0d53f5882470d1b170a6d2af2e44b77588a509a46b45cbedb6b7c1c012`, with 147 decoded instructions and `RET 4`. Exact tracked-object acquisition calls it at `0x457127`; that 91-byte caller freshly replayed. The actual SystemEffectObject vtable begins at `0x6C2860`.

The source specializes the actual typed pool. Under an ordinary scoped lock it either creates a SystemEffectObject and appends its slot and generation, or reuses a free slot, updates the generation and reconstructs the object. It publishes the observed two-word handle and returns the checked slot. The guard uses normal C++ inlining rather than a forced inline directive. The current shared AnimationSpriteState constructor is bound to its independently exact native `0x421FF0`; no earlier obsolete class-name alias is used. See `SYSTEM_EFFECT_TRACKED_ACQUIRE_2026_10_29.md` for the prior private type and allocation evidence.

## The remaining byte is a register-encoding difference

The complete 498-byte probe has the same 147 instructions, 14 call roles,
13 internal branch edges, stack homes and data operands as the 499-byte
native body, apart from register assignment and the resulting displacements.
Native keeps the slot in EDI and the fresh object in EBP; the source reverses
those roles. In the reuse arm the checked list receiver is also EDI rather
than EBP. The vptr store at `0x00456C25` consequently uses `[EDI]` instead
of `[EBP+0]` and is the only instruction that changes width. See
`build/system-pool-work/sol303-main-edges.json`.

The published WORD writes and generation extraction are not driving the
allocation: the `memcpy`/shift form used by the exact weather pools compiles
byte-identically here. So do RTM, visibility of the actual animation-state
constructor, and putting this specialization alongside the exact CSelect
and InfoEffect pools. Bundling the slot with the object or generation in
an acquisition record adds four or eight frame bytes without restoring the
register roles. Keep the independent locals. Compare `sol304-sibling-shape.txt`,
`sol305-{rtm.json,real-ctor.txt,sibling-context.txt}` and
`sol-turn20-pool-state.txt`. Use the actual caller and cleanup-provider
graph for the next context trial.

## Cleanup envelope

The target FuncInfo at `0x006E19FC` has three unwind states. The 27-byte GS
handler, 36-byte FuncInfo, 24-byte unwind map, and all three funclets
(8, 11 and 17 bytes) agree after resolving their relocation fields. The
lock action uses the same guard stack home, but binds by role: the COFF
guard destructor tail-calls the wrapper's `leave`, while native `0x00401870`
contains the direct Win32 call. The placement-delete action reaches the
one-byte no-op at `0x00402810` with two DWORD arguments. The raw metadata and
both role bindings are recorded in `build/system-pool-work/sol303-pool-eh.json`.
Neither the main body nor the local guard provider is an exact match.
