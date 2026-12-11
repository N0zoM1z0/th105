# Complete Boost parser code and compact-switch metadata

Two additional original Boost release parsers are fully canonical exact,
including every source COMDAT byte rather than merely a code prefix:

- parse_perl_extension6B04E0:2478 code bytes and 107 suffix bytes,2585 total.
  Complete payload SHA-256:
  c04eff569ee473d888d037b45e445cf1a6af9cccc65a919285cd13d7b1abcf29.
- parse_extended_escape6AF880:1407 code bytes and 128 suffix bytes,1535 total.
  Complete payload SHA-256:
  16946d68fb558c1a76a9902c29f863b1f9d6a4b59f3ddd18f129954a6f937326.

The original Japanese v1.06a executable remains
56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e.
Only the unchanged verified Boost instance TU with its established NDEBUG
configuration is compiled. No library implementation or compiler flags change.

## Why the earlier section lengths were not codegen mismatches

The source 2585/native2478 and source 1535/native1407 comparisons mixed total
COFF section lengths with native callable lengths. Direct inspection shows
all code bytes agree after relocation replay. The remaining source bytes are
actual compact-switch metadata, not an omitted code tail:

- First parser: two-byte8BFF alignment,13 jump words,53 index bytes.
- Second parser: one-byte90 alignment,21 jump words,43 index bytes.

Every jump target is a decoded instruction inside the complete code extent,
and every code instruction is reached by the closed CFG including the switch
cases. The metadata ends before the next candidate entry. None of those 235
suffix bytes is counted as authored or library callable code.

## Narrow complete-payload verification

coff_switch_payload.py accepts only one fully bounded compact switch suffix.
Its exact contract records complete payload size/hash, code-relative load/jump
sites, table/map offsets/counts and actual alignment bytes. The entire fresh
canonical COFF tail must equal the entire target payload, including alignment,
all jump destinations and every index byte. Truncation or extra source bytes
fail; no region is masked or skipped.

The verifier additionally requires:

- Exactly the declared partition: complete code ending in RET, supported
  zero/one/two-byte alignment, all jump words, then the complete byte map.
- Actual MOVZX byte-map load and matching indexed JMP, with local COFF DIR32
  fields. Every table word has exactly one local DIR32; no map/alignment
  relocation or externally aliased local label is accepted.
- A matching 32-bit unsigned CMP/JA range guard. One observed intervening
  MOV of a byte register to an ordinary stack byte is allowed because it
  changes neither flags nor index. Other intervening instructions are rejected.
- Map indices cover and stay within all declared table entries. Destinations
  are owned instruction boundaries; branches cannot bypass the guard, escape
  code, enter metadata or introduce another indirect jump. All code is reached.
- The exact fixed-base, relocation-stripped target profile. This original EXE
  has no base-relocation directory; source COFF relocation proof is retained
  rather than inventing target HIGHLOW records that do not exist.

Normal unit comparison now runs this additional proof whenever switch_payload
is configured, in JSON and text modes. A code-prefix match with failed suffix
proof becomes blocked, never exact. Existing-object comparison uses the same
gate. The metadata contract and verifier are included in input hashes. Other
ordinary and owned-extent comparison paths are unchanged.

The origin validator also runs the mandatory complete proof before its existing
full-inventory code fingerprint/coverage check. Its old alignment-only path and
single-occurrence REL32 anchor rules remain unchanged. Separate payload call
bindings replay repeated parser calls through the ordinary canonical comparator;
they do not broaden the old provenance mapping syntax.

## Validation and accounting

Twelve new tests reject wrong sizes/hashes, byte changes, unowned/invalid cases,
index/guard changes, unsupported intervening instructions, missing/extra/foreign
relocations and additional indirect jumps. Build-level tests require failure
in JSON/text modes and retain successful full-payload receipts.

The public boost-regex-release-library-origin unit now passes six functions:
4800 code bytes plus 235 parser metadata bytes. Both new full-inventory origin
anchors pass. All 15 previously accepted connect/narrow/effect-deque canonical
roots freshly pass, as do eight prior origin rules covering 244 physical bodies.
Default CI 223 and whitespace checks pass. No cold whole-corpus reconstruction.

New rule: boost-release-switch-library-106a. Anchors:
config/boost-release-switch-origin-anchors.toml.

Two library exclusions add 3885 code bytes only: excluded 1710, review 524.
Authored exact 1576 /448613 bytes, source 1773, authored 1793, mapped 1800 and
units 759 stay unchanged. No authored or helper-byte inflation.

## Four more envelopes through the unchanged gate

A bounded discovery pass over both already-verified original instance objects
found four more complete compact-switch candidates. Discovery was explicitly
non-acceptance: their actual source objects subsequently passed full canonical
replay and the same closed-code/table/index-map verification:

- fixup_pointers6A0DC0:118 code /154 payload,5 jump entries/14 indices.
  SHA-2563b20771b36e09d652b866d77c022f954e39efa0d9e20c56f449d276d99061fc4.
- probe_leading_repeat6A0EE0:84 code /126 payload,4 entries/26 indices.
  SHA-256c8cac4ec2f944f3f63d7c3a6d7854bf523a951731f093a4e66b4225b8e6698b2.
- calculate_backstep6A2C40:196 code /255 payload,8 entries/27 indices.
  SHA-256b7c69efa4a770cc96bc756ef49eea4b2900c683f86c00f7caeb782d4e7092a72.
- parse_repeat6A7C90:546 code /583 payload,2 entries/27 indices.
  SHA-256c3602e59ffd86be47c4c5e6592f9bd7eca91ffc07e3ae6fedf5fdf57849355ff.

All 944 code bytes and 174 metadata bytes pass. The first two reproduce under
both reference assertion configurations, so their equality does not distinguish
the original assertion macro. Public reproduction retains the same dedicated
release wrapper. No source, compiler flags, verifier or tests change here.
The two remaining append_set reference sections remain genuinely nonmatching
in both configurations; section-size similarity is not accepted as equality.

The expanded full-inventory switch rule passes all six physical bodies/4829 code
bytes, each with its entire canonical payload. Only the four newly reviewed rows
change classification; the previous two are not counted again. The public release
unit now passes ten canonical roots:5744 code bytes plus 409 metadata bytes. Default
CI 223 and whitespace checks pass.

Excluded 1714/review520; exact 1576 /448613, source 1773/authored1793/mapped1800
and units 759 remain unchanged. No authored credit or table truncation.

## Three more complete payloads under `/EHs`

The pinned narrow Boost instances match the following switches under the
[`/EHs` profile](BOOST_RELEASE_LIBRARY_ORIGINS_2026_10_31.md#the-two-large-append_set-overloads):

| Entry | Callable / payload bytes | Jump words | Index bytes |
| --- | ---: | ---: | ---: |
| `create_startmap` `0x006AD690` | 915 / 1,014 | 17 | 30 |
| `unescape_character` `0x006A9860` | 767 / 860 | 13 | 40 |
| `parse_set` `0x006AFE80` | 479 / 516 | 9 | 0 |

All three have one alignment byte after the callable. The ordinary unit
comparison validates the full domains, the owned destinations and the local
table relocations. This also closes the caller of both `append_set`
overloads. The start-map builder's long-set predicate `re_is_set_member` at
`0x006A9BC0` matches all 1,299 bytes including its loop padding.

The escape decoder, bracket parser and membership predicate replay another
295 native EH bytes. The map builder has no EH. See
`build/boost-w32-current/continuation4-switch-{formal,eh}.json`; the public
command is `scripts/repo-python scripts/build.py --unit boost-regex-checked-set-builders --compare --json`.

## Basic escapes, Emacs classes and primary collation

The larger COFF sections for the basic escape parser and Emacs class builder
contain switch data, not extra instructions. The same `/EHs` unit now replays
these full payloads and the primary transform used by `append_set`:

| Entry | Callable / payload bytes | Jump words | Index bytes | EH bytes |
| --- | ---: | ---: | ---: | ---: |
| `parse_basic_escape` `0x006B1EF0` | 997 / 1,165 | 15 + 6 | 25 + 53 | 79 |
| `add_emacs_code` `0x006B0F00` | 761 / 896 | 11 | 88 | 79 |
| `transform_primary` implementation `0x006A7660` | 840 / 856 | 4 | 0 | 160 |

The basic parser sets `BL=1` between the bound and its branch; the collation
switch saves the output pointer and sets the EH state there. The switch
verifier recognizes those flag-preserving forms and still rejects selector
writes and branches into the middle of the guard. The Emacs builder uses a
five-byte `punct` array and a separate one-past pointer; the literal replay
checks the entire array, not the following padding.

Both class lookup functions (`0x006A7A80`, `0x006A5D20`) replay, including
171 EH bytes and the 22-word class mask table. The primary forwarding body
at `0x006A9600`, the Windows transform bridge at `0x006A4390` and the checked
string `assign` at `0x006A5C80` replay in the same object. These are library
and STL bodies, not authored matches.

All 21 entries in the focused unit pass. The independent EH replay binds
handlers, `FuncInfo`, unwind tables and funclets against the fresh formal
object; the five new EH owners account for 489 distinct bytes. Local evidence:
`build/boost-w32-current/goal-escape-{formal,eh}.json`.

## Start-map builder and repeat classifier

The stock narrow Boost 1.40 release build matches the entire `create_startmaps`
COMDAT at `0x006B0090`: 601 callable bytes, three alignment bytes, four switch
words, and a 12-byte selector map. Its `get_repeat_type` helper at `0x006A1180`
also matches: 89 callable bytes, three alignment bytes, five switch words, and
14 selector bytes. Replay both with `scripts/repo-python scripts/build.py
--unit boost-regex-release-library-origin --compare`. The other entries in that
unit, including the shared `calculate_backstep` caller, remained exact.

The builder also reproduces 124 EH bytes: the 40-byte GS handler at
`0x006BCF68`, 36-byte FuncInfo at `0x006E3338`, 24-byte unwind map at
`0x006E3320`, and three eight-byte cleanup actions at `0x006BCF50` through
`0x006BCF67`. Those actions release the work vector, the error-message string,
and the `regex_error`. The six-byte `regex_error::raise` at `0x006B55B0`
replays separately from upstream `regex.cpp`, including its call to
`boost::throw_exception<regex_error>` and one trailing `INT3`. Local evidence:
`build/boost-w32-current/cont27-startmaps-{formal,eh}.json`.

## Extended parser and capture-start matcher dispatch

The same Boost release unit also matches `parse_extended` at `0x006B28F0`
(443 callable bytes, 534 with its switch) and checked string-iterator
`match_startmark` at `0x006AE600` (507 callable bytes, 532 with its switch).
The parser uses 16 jump words, 26 selector bytes, and seven tail jumps to
other parser methods. The matcher uses six direct-index jump words and
matches its 11 call sites, including capture-state preservation and the
checked iterator failure path. Both tables have one byte of alignment;
neither body installs an EH frame. All 18 comparisons in the release unit
pass, and the start-map builder's 124 EH bytes still match in the rebuilt
object. Local evidence: `build/boost-w32-current/cont28-dispatch-{formal,eh}.json`.
