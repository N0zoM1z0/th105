# Battle setup and camera share live fighter coordinates

The battle controller's roster replacement and initial pair setup now call the
real `GlobalBattlePairState` providers through one shared declaration. The
camera state previously lived only in its provider TU, while callers used two
undefined receiver aliases; roster replacement additionally declared all four
coordinate arguments as `int *` and recovered them with raw offsets.

Both callers now pass `&first.x_ec`, `&first.y_f0`, `&second.x_ec` and
`&second.y_f0` as `float *`. The shared header exposes the existing 0x6C state
and asserts the pointer offsets. Native `0x426B90` stores these live addresses
at +44/+4C/+48/+50 in parameter order. The camera update reads through them,
so this is a retained connection to the fighter positions, not a coordinate
snapshot. Initial pair setup `0x427320` installs the same pointer roles and
performs its established initialization/update sequence. No policy, update
ordering, global address or ownership/lifetime is changed.

## Complete comparison

Three units were rebuilt serially against the pinned Japanese 1.06a target.
All nine roots remain exact:

- Controller initialization 470880: 479 bytes; roster preparation 470A60: 337.
- Pair initialization 46AE70: 279 bytes.
- Pointer publication 426B90: 31 bytes; camera updates 426BB0/426DF0: 561/948.
- Camera initialization 427320: 106 bytes; sibling helpers 428030/465100: 55/38.

The provider's complete COFF contents and relocations are identical. Caller
objects retain every section byte; only three call relocation symbol names
and the pointer accessor's return-type debug symbol change. The three binding
entries resolve those real declarations to the same native addresses.

The original input migration and baseline edits remain separate and are not included
in that checkpoint. The caller-typing change did not add authored bytes.

## Global construction

`GlobalBattlePairState::GlobalBattlePairState @ 0x00426B80` is exact at
3/3. CRT slot `0x006C02DC` points to the startup thunk `0x006BE950`, which
loads `0x006FBCC0` and jumps to this constructor. The camera object occupies
0x6C bytes of PE zero-fill up to the stage BGM map at `0x006FBD2C`. The
constructor does not write that storage; the later camera and pair setup
methods do. A trivially default-constructed scalar aggregate would emit no
initializer, whereas the out-of-line empty constructor reproduces both entries.

`src/battle/BattleSetupStateStorage.cpp` supplies the single typed global. VC8
emits a 0x6C-byte `.bss` symbol, a 10-byte `.text$yc` initializer and a
`.CRT$XCU` record. The initializer matches in full after replaying DIR32 `+1`
to the object and REL32 `+6` to the constructor. The four-byte CRT record also
matches after replaying its pointer. The startup thunk remains compiler-owned.

```bash
scripts/repo-python scripts/build.py --unit gpt-web-battle-setup-state-helpers --compare --json
scripts/compile-unit.sh src/battle/BattleSetupStateStorage.cpp build/battle-setup-lifetime-work/BattleSetupStateStorage.obj
objdump -h -t -dr build/battle-setup-lifetime-work/BattleSetupStateStorage.obj
```

The scoped comparison and replay outputs are in `build/battle-setup-lifetime-work/`.
The nine existing roots across the three units above still match, including
all three caller functions switched from raw addresses to the actual global.
