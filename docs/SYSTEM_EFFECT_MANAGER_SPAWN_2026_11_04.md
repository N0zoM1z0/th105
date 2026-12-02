# System-effect manager spawn

The November 9 value-return recovery closes the complete root at **125/125**.
The earlier frame mismatch below is retained as the failed explicit-result
model, not the current status.

Scope: Japanese TH105 1.06a, executable SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The complete 125-byte body at `0x00458340` has SHA-256
`fb7c209236cf71b44bfd6bdebd6831442618fd0f2d5310c6c6744faec56182e1`.
The Scenario command interpreter calls it at `0x0045942A`.

The body obtains a tracked SystemEffectObject from the actual manager, loads
and assigns a texture handle, configures its sprite with the returned width and
height, stores x/y and the sign-extended 16-bit mode, then calls the object's
virtual reset and returns it. Exact existing acquire/link and sprite setup
providers independently support the owner and operation identities. The
99-byte texture loader is now independently exact in the real CSV/bitmap CIL
context.

The earlier explicit-result local produced a 12-byte frame rather than the
target's 8-byte frame. The value-return interface recovered that lifetime on
November 9. The current source and complete canonical hash are given above.

## Virtual member-pointer thunks

Native Scenario update and render materialize `0x00454F30` and `0x00454F40`
as pointers to the SystemEffectObjectBase update and render virtual members.
A tracked pinned-VC8 witness emits the same complete five-byte thunks, each
unique among the current candidate spans. Their native bodies and the two
pointer-immediate sites are pinned as compiler-generated origin evidence.
These ten bytes are excluded from authored progress, not newly matched game
functions.

## Bounded observer, 2026-11-04

A fresh pinned-compiler build and the hash-attested native body were executed
in an isolated x86 observer with five signed mode values, including both
16-bit extremes, and five finite coordinate pairs. The observer substitutes
controlled allocation, texture-loading, sprite-setup and virtual-reset calls;
it checks their order and arguments, the signed mode and coordinate stores,
return object and stack cleanup. All five native/source traces agree. A test
mutating the emitted mode-store offset is rejected by the trace comparison.

This covers only those fixtures and stubbed dependencies. It does not exercise
actual resource I/O, GPU rendering, allocation failure, operating-system EH or
the full game, and does not change the nonexact byte status.

## Four-byte texture return closes the frame, 2026-11-09

The texture loader's result is the existing four-byte `TextureHandleResult`
value, returned through VC8's hidden member-result pointer. Other recovered
texture callers already use this contract. Applying it to this caller removes
the named `token` local without changing the texture loader or shared headers.

Native `0x458349` loads the path before `0x45835A` takes the same, now-dead
argument slot for the result. Ordinary C++ value-return lowering reproduces
that lifetime automatically. The fresh frame changes from 12 to 8 bytes and
all 125 bytes match, including the three direct-call relocations, the title
manager address and the virtual-reset tail ending in `ret 16`. No explicit
argument-slot aliasing or register constraint is used.

Reproduction: `scripts/repo-python scripts/build.py --unit
gpt-web-system-effect-manager-spawn --compare --json`. The relocated source SHA-256
now equals the target hash above. Both existing observer tests pass, including the
changed-mode-store negative case.

Factory forced-recompile job `job:d97cbbccf07c4a739d36185e86996fd1` returned
`pass` / `accepted`; receipt
`receipt:85f48a5df3fc4de463364c9241075cfb4c004a901cc059ad0fe71a4012f4110d`.
The local source/unit checkpoint preserves all unrelated input-migration work.

## Shared texture interface, 2026-12-02

The spawn now calls the actual `TitleResourceManager` through its shared
three-argument inline overload. That overload returns a handle value from the
existing four-argument output method. Ordinary inlining preserves the complete
125-byte caller, including the same reused result slot and all relocations;
the caller's binding now names the real output method. The existing loader
remains 99/99, and all 15 accepted functions in its CSV unit pass.

A separate direct value-return implementation emitted 93 bytes: it lacked one
four-byte stack slot present in the native loader. That model was discarded.
The shared inline API removes the declaration-only `SpawnTextureCall` without
introducing a second loader implementation. Reproduce both scopes with
`build.py --unit gpt-web-system-effect-manager-spawn --compare --json` and the
accepted addresses in `exact-first-csv-file-loading`.
