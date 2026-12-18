# Profile deck editor constructor `0x0044AAC0`

The original Japanese 1.06a constructor matches **2,136 callable bytes and
380 cleanup/EH bytes**. Its three bytes of unreachable loop alignment are
compared but not counted, leaving **2,133 authored bytes**. The two signed-byte
number getters also match independently at 7 and 15 bytes.

## Exact match: the texture result belongs to the real resource manager

`src/ui/profile/ProfileDeckConstructor.cpp` calls the existing inline
`TitleResourceManager::load_texture(path, &width, &height)` overload. The
wrapper passes a local scalar out slot to the real loader at `0x00404C90` and
constructs the handle value from the returned pointer.

The former opaque value-return declaration produced the right early texture
instructions but left 58 differing byte positions later, from `0x0044AF27`.
The slot-group loops and subsequent operations allocated EDI/EBP in reverse.
With the inline overload, a read-only C2 trace still gives the two loop
counters priorities 79 and 80, but assigns them EDI and their advancing slot
pointers EBP. The loop source is unchanged. Calling the explicit out form
without the wrapper first differs at `+16` in the prologue.

Two rejected controls help explain the residual. Changing `i < 5` to
`i <= 4` flips the loop allocation but emits the wrong `CMP/Jcc`. A late
reference to the design slots corrects the loop allocation and the deque
count-before-head addition at `0x0044B209`, but introduces ten differences
in the first four binding calls. Their address setup is already out of order
at C2 `Color` entry, before final scheduling. Neither control belongs in the
selected source.

## Layout and lifetime evidence

- The exact character-select update at `0x004485B0` calls the constructor at
  `0x0044863D` for a `0x6B0`-byte menu. Vtable `0x006C222C`, COL `0x006D8610`
  and RTTI `0x006E6DDC` identify `CProfileDeckEdit`. The constructor stores the
  incoming stand-sprite pointer at `+0x0C`.
- The actual `CSprite`, `CTile`, design and resource members explain the
  construction and unwind order. See [the sprite layout note](PROFILE_DECK_REAL_SPRITES_2026_11_02.md).
  The local resource path and formatted text buffers are 260 and 1,024 bytes;
  the font configuration is `0x128` bytes. The horizontal cursor binds to
  `InputManager+0x38`, unlike the card-list vertical cursor in `0x00449E90`.
  The explicit input guard preserves the native null path.
- The numeric adapters are `TNumberValue<char *>`: target RTTI names `PAD`,
  and both getters sign-extend. Their vtable at `0x006C21A4` refers to
  `0x00448B20` (integer) and `0x00448B30` (float). The constructor binds all
  three values through `CDesignNumber::number_18`.

## Replay

```sh
scripts/repo-python scripts/build.py --unit exact-first-profile-deck-constructor --compare --json
scripts/repo-python scripts/audit-profile-deck-constructor-eh.py
```

The callable ends after `RET 12` at the exclusive boundary `0x0044B318`.
The jump at `0x0044AF2B` skips one three-byte alignment instruction. Strict
comparison includes that instruction, 62 REL32 and 24 DIR32 fields, and
matches SHA-256
`676347f8efb9b309b9813cad58a5acad51732fc7573a85f3dfe8a3ffb2a14012`.

The audit compares twelve cleanup actions (202 bytes at `0x006B9EF0`), the
46-byte GS handler at `0x006B9FBA`, and 132 bytes of `FuncInfo` and unwind
entries at `0x006DFB14`. The same object emits five exact, already-excluded
VC8 helpers: map destructor `0x0043DED0` (52), range erase `0x0043D100` (201),
iterator-deque destructor `0x00448DE0` (5), `_Tidy` `0x00420A80` (104), and
string destructor `0x00401E00` (38).

Local receipts are `build/profile-ctor-work/sol50-{formal,full-audit}.json`.
The exact caller, both getters and the affected `0x0043BBC0` emitted-origin
anchor also replayed. The tracked commands regenerate the accepted evidence
without the discarded trial objects.
