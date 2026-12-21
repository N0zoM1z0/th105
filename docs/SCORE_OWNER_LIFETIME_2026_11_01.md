# ScoreData owned-prefix construction and implicit destruction

Current source uses `src/config/ScoreData.hpp` and `StoryCardResultRecord`.
The loader now matches all 1,672 bytes; see the [loader note](SCORE_LOAD_2026_10_26.md).
The [story result batch](SEMANTIC_HISTORY.md#story-card-results-preserve-attempts-clears-and-best-remaining-time)
also replays the constructor and destructor's remote unwind graphs.

The complete ScoreData constructor 43E1A0 is canonical 306/306 and adds 306
authored exact bytes. The separately emitted implicit destructor 43DF10 is
canonical 393/393 but compiler-owned, with zero authored credit.

## Actual source lifetime

The members, now in `src/config/ScoreData.hpp`, supply the source types:
two checked unsigned sets, four int vectors, a common int/int map, twenty
per-character maps at+A8 and twenty 24-byte-record vectors at+198. The pointer/
array fields and their ordering are independently consumed by exact defaults
and persistence. The new lifetime view models the observed owned prefix through
+2D8, not an assertion that no unobserved trivial tail exists in the original
nominal class.

After those members construct, the authored constructor body clears only
initialized_00. Native 43E2BB performs this last store. An initializer-list store
would occur before the members and is not substituted; other scalar flags,
arrays and padding are not reset by this constructor. Loader zero-initialization
of the actual static object is a separate operation.

The source defines the corresponding static lifetime. This naturally emits
the implicit destructor and its registration callback. There is no authored
destructor declaration or body in selected source, no handwritten member
cleanup, manual vptr write, duplicated construction/destruction, assembly,
padding local, register assignment or synthetic exception control.

A preliminary explicit-empty-destructor diagnostic also reproduced 393 code
bytes, but it is not the selected provenance witness. The selected real static
lifetime independently emits that complete destructor implicitly.

## Complete code and callbacks

- Constructor 306, all 92 instructions reachable, RET at 43E2D1:
  991bc3a6dde8fab75eeea8f3d07879689361f418cc7e241cc8ff31a513ec690c.
- Implicit destructor 393, all 128 instructions reachable, RET at 43E098:
  3ace549e00663599e8e143969780c8a6806b4b3ebada3123e36e4facca547c1b.
- Native map constructor 43E0A0/43, vector constructor 4460D0/14,
  map destructor 41F0C0/52 and vector destructor 435F90/42 all freshly match
  their entire source emissions. The 14-byte vector constructor stays review
  under the unchanged generic minimum-byte policy; no new helper credit.

The constructor passes count 20/stride12 and count 20/stride16 to the original
VC8 array-construction helper. The destructor reverses the real member order
and passes the same complete destructor callbacks to the array teardown helper.
All call fields and callback addresses are resolved. Full callback bytes are
pinned independently before they bind the root's absolute pointer arguments.

The native handler addresses 6B8F2B/6B8E9B are bound at the actual source fields.
Their 16-byte prefixes establish address ownership only. This checkpoint does
not claim full equality of remote EH FuncInfo/unwind maps or execute exception
unwinding. Every byte of each bounded ordinary function remains compared.

## Independent static ownership

Native initializer 6BEC30/22 loads ScoreData6FCC98, calls 43E1A0 at 6BEC35, and
registers callback 6BF170 through _atexit68AF1E. The callback's complete 10-byte
body loads the same object and tail-calls43DF10. The source-generated .text$yc/
.text$yd functions reproduce both whole bodies after their named COFF link
relocations. The ordinary .text comparator was not relaxed to accept these
sections: a separate private section-aware metadata witness resolves every
original field and compares all 22/10 bytes.

Initializer SHA 256:886bc2e6e4ccd9aa80fe766cb0afce0d97f7c831ff4583e166e530f34f5013d7.
Callback SHA256:cfd5e50e3e789c911dd746c0c80f428de27f883e57941926e1ca1594abbc9a55.
No new initializer candidate or byte credit is invented. The existing callback
classification is preserved.

## Provenance and regression

The implicit destructor's separate generated-origin rule freshly recompiles
selected source and verifies 329 non-relocation bytes, all repeated named call
sites, its complete 393-byte native hash, full-inventory uniqueness and the
existing callback's actual E9 edge. Its 0.70/24/no-tail thresholds are unchanged.
The constructor is the only new matches.csv row.

taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit exact-first-score-data-lifetime --compare --json
    taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit exact-first-score-defaults --compare --json
    taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit exact-first-score-persist --compare --json

All six lifetime-unit functions passed in this checkpoint, as did defaults
(2,428 bytes) and persistence (1,155 bytes). The loader was outside this
checkpoint's scope; its operand-order residual was resolved later.

Receipts:build/frontier-score-owner-lifetime-20261101/final.json, defaults.json,
persist.json, static-witness.json and canonical.json.
Source:src/config/ScoreDataLifetime.cpp. Default CI 312 passes.

Exact 1586/450027 authored bytes; source 1788/authored1808/mapped1815,
excluded 1805/review414/units767. No destructor, callback, template or metadata
bytes enter the authored exact numerator.

The subsequent SCORE_VECTOR_DEFAULT_2026_11_01.md proof separately classifies
4460D0/14 through its complete original member and actual array caller. The
generic minimum-byte policy is unchanged; there is no additional authored or
parent/EH credit.
