# Story battle-info update source, 2026-11-03

`BattleInfoRecordF8::update_story_471930` is exact in
`exact-first-story-info-update` (323/323 bytes, commit `1bae2117`). Inline
ternary clamps preserve the native health and secondary-gauge arithmetic.
The native body has SHA-256
`7422f38ee095768cde15559079fe5d8fef4b61440a84782d4eb334753ec2285a`,
118 decoded instructions and two return paths. The exact InfoManager update
calls it at `0x471CA7`. The related normal-mode update at `0x0046FF30` now
matches separately in `exact-first-battle-info-record-update` (2,005 bytes).

The Story update smooths displayed health and the secondary gauge, publishes
countdown progress, and updates byte-wrapping alpha, colors and visibility.
[Story update evidence](STORY_INFO_UPDATE_2026_10_28.md) documents the fields,
callback reloads and control flow.

The earlier ownership controls below predate the exact comparison. That
source emitted 321 bytes and first differed at offset 67.

## Shared health ownership, November 10

The shared record now declares its +0x08 cell as a union of the normal-mode
float `height_ratio_08` and Story-mode integer `story_health_08`. The exact
Story binding at `0x471A80` initializes the integer member and passes its
address to the integer gauge. The update at `0x471930` reads and writes that
same member directly, removing the former float/int lvalue reinterpretation.

Story binding also uses the actual `BattleInfoRecordF8` fields instead of a
second unrelated record view. Its UI pointers at +0x20/+0x24 are `secondary_20`
and `group_24[0]`; the number receivers at +0x70/+0x74 are `group_60[4]` and
`group_74[0]`. Normal-mode initialization and rendering retain the float union
member. The record remains 0xF8 bytes, with no new field or storage allocation.

The before-and-after builds of all ten header consumers had identical
non-debug COFF sections and symbolic relocations. The 23 previously exact
roots, including the 351-byte Story binding, still matched. At that point,
Story update was still 321/323 and the separate normal update at `0x46FF30`
had an unresolved local checked-deque helper relocation.

## Real Fighter ownership, November 10

The update now reads the existing `Fighter` object directly. The removed
`StoryInfoFighterView` duplicated five fields already owned by `Fighter`:
health +0x174, maximum health +0x176, secondary health +0x47C, remaining
frames +0x64C and initial duration +0x650. Compile-time offset checks cover
these accesses without changing the shared class. The raw target uses signed
word loads for the three health fields and signed dword arithmetic for the
countdown. `FighterSequenceFinalize.cpp` copies +0x650 to +0x64C, and
`FighterContinuity.cpp` decrements positive +0x64C values, linking the HUD's
countdown to the existing fighter lifecycle rather than a separate overlay.

VC8 builds before and after this ownership change had identical COFF section
contents and symbolic relocations. That comparison still emitted 321 bytes
against 323 and first differed at +67. Native secondary smoothing keeps its
target in EBX and displayed value in EBP. It computes the quotient in EDI,
then moves EBP to EAX for subtraction. The older source used EBP/EDI and an
EAX quotient; changing field ownership alone did not fix that allocation.

The directly calling `cross-v106a-info-manager-runtime-core` unit was rebuilt:
`0x46E5A0`, `0x471C90`, `0x471D00` and `0x471D10` all remained exact.
