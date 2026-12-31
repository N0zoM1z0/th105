# Position independence in the native TH105 build

The native game is position independent (PI) when code and data can move
inside the executable at link time and every reference still reaches the
intended function, object or member. Moving the whole image (ASLR) is a
separate property. Target member offsets, layout assertions and file formats
stay as the target defines them. The checks follow TH08's split into
references, shared storage, bulk operations and an exercised layout change;
ReC98 describes PI as replacing numeric addresses with symbols
([ReC98 FAQ](https://rec98.nmlgc.net/faq)).

## Running the checks

```sh
scripts/repo-python scripts/probe-game-link.py
scripts/repo-python scripts/probe-game-link.py --variant reloc --relocatable
scripts/repo-python scripts/probe-game-link.py --variant reversed --relocatable \
    --reverse-objects --base 0x10000000
scripts/repo-python scripts/audit-native-pi.py reloc
scripts/repo-python scripts/audit-native-pi.py reversed --against reloc
```

A variant relinks the objects of the last full build under
`build/game-link/variants/NAME/`; it does not recompile. `--relocatable`
keeps base relocations, which the audit needs: VC8 LTCG objects carry CIL,
not COFF relocations, so the linked image is the place to see which operands
are addresses. The audit exits 1 on an unexplained finding:

1. **Absolute references.** Every 32-bit code operand and aligned data dword
   that points into the image must carry a base relocation. The remaining
   values are listed in `CONSTANT_OPERANDS` with what they are.
2. **Shared storage.** Writable data symbols with a target address (exact
   units and `reccmp-relocations.csv`) keep the target's relative offset when
   one lies inside another's proven extent, the largest relocation addend
   exact code takes from it. No target address may map to two native objects.
   Read-only symbols that the target places at one address may be emitted
   more than once; every copy must hold the same bytes.
3. **Reach.** Every relocation addend stays inside its symbol's native object;
   `REACH_EXCEPTIONS` lists biased indexing whose effective address stays
   inside.
4. **Bulk writes.** `rep stos`/`rep movs` and `memset`/`memcpy` on a constant
   global destination stay inside that object.
5. **Initialized data** (`--against`): every data symbol present in both
   variants holds the same bytes, and each relocated dword reaches the same
   symbol and offset (or the same bytes, for unnamed library data). The map
   gives no object sizes, so a difference right after a zero or pointer byte
   is counted as an unsized tail, not a finding. Unrelocated dwords in the
   target address range must hold the same values in both layouts.

## Findings fixed

The first run found two target members the native build had split into
separate globals. Both kept the exact comparisons at zero differences while
the game read or wrote the wrong storage:

- `0x006FC5FC` is `GameConfig::default_game_type_64`. Match preparation
  (`0x0043AC60`) publishes it as the match identifier; the native build read a
  zero-initialized stand-in instead.
- `0x00703588` is the profile IME controller's maximum length at
  `0x00702B80 +0xA08`. `ProfileEditor168::initialize` (`0x00427BD0`) writes
  the record limit there. The native build wrote a separate global, so the
  limit never reached the text entry: typing 30 characters into a new
  profile name ran past the field, where the original and the fixed build
  stop at the same place (`build/game-link/run/pi-name-*`).

Two source files that cast retail addresses to pointers,
`src/battle/BattleRoundReset.cpp` and the `CoreContracts` validator, were in
no unit and not in the game; both were removed. No compiled source converts a
target address to a pointer.

Both members now name the owning object, the stand-in relocation rows are folded into
the owners' rows, and the 336 exact units that compile the changed files
still compare at zero differences, apart from the known `0x0041BFA0` residual.

## Layout experiment

`reloc` keeps the normal order and base; `reversed` passes the game objects to
the linker in reverse order and loads at `0x10000000`. In `reversed`, 15,010
of 15,017 map symbols moved, for example:

| Symbol | `reloc` | `reversed` |
| --- | --- | --- |
| `g_application_state` | `0x007210B0` | `0x10321F08` |
| `??_7Youmu@@6B@` | `0x006EAA6C` | `0x102E7B64` |

Both variants pass every check: 41,411 and 41,350 relocated code operands
and no unexplained value in the target address range; 162 writable symbols keep
their target member offsets; 1,331 data symbols keep every proven offset
inside their object; 7 constant-destination bulk writes stay inside their
object; 5,276 initialized objects hold the same bytes and pointer targets in
both layouts; the 131 unrelocated dwords in the target range (zlib's fixed
decode table, Shift-JIS text and CRT tables) hold the same values in both.

## Frame-level replay check

`scripts/trace-battle-frames.py` runs a staged executable and, whenever the
battle frame counter advances, records both fighters' position, velocity,
acceleration, facing, action, sequence, frame, timer, health and fourteen
further state fields, plus the Mersenne Twister index and its current word.
It keeps a snapshot only when three reads 1 ms apart agree; with two reads
and no gap, about 20 of 11,000 frames were caught mid-update.
`scripts/compare-battle-frames.py` compares traces by round and frame.

```sh
scripts/repo-python scripts/trace-battle-frames.py STAGE --original --out original.trace
scripts/repo-python scripts/trace-battle-frames.py STAGE --map build/game-link/variants/reversed/th105-game.map \
    --out reversed.trace
scripts/repo-python scripts/compare-battle-frames.py original.trace reversed.trace
```

Stage the whole installation (`th105a/b/c.dat`, `configex.ini`, `config.dat`,
`score.dat`, `Profile/`) with one replay in `Replay/`, then from the title
press Z, Down six times and Z, Z, Z to play it.

Five replays were traced in the original, the normal native build and the
`reversed` variant: Reimu vs Marisa (recorded by the native build), and
Youmu vs Marisa, Remilia vs Sakuya, Suika vs Suika and Komachi vs Alice
(recorded by the original). A second original run of the first replay
matched the first on all 10,934 common frames.

| Build | Frames compared | Values | Differing frames |
| --- | ---: | ---: | ---: |
| Native | 43,076 | 2,239,952 | 0 |
| `reversed` | 43,084 | 2,240,368 | 0 |

Traces, replays and the parallel drivers are in
`build/game-link/run/pi-frame-traces/` (since removed).

## Scope

The checks cover the game, linked CRT, Boost, libpng, zlib and Ogg Vorbis
code in the image. Two things are not proven statically: bulk writes through
a computed destination, and object sizes, since the map bounds an object
only by the next symbol. Seventeen target read-only addresses are emitted
more than once (string and float literals, and the file-reader vtable shared
by two view classes); every copy holds the same bytes. The frame traces
sample battles only; menus, network play and the profile editor were checked
by playing them.
