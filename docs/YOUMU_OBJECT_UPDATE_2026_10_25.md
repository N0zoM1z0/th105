# YoumuObject complete update `0x0053CEA0`

> [!NOTE]
> **Status update (2026-12-31):** `YoumuObject_update_action_state`
> (`0x0053CEA0`, 25,944 bytes) is exact in `exact-first-youmu-object-update`.
> The note below keeps the results and names of its own date.

## Observed target facts

This packet covers the original Japanese 1.06a executable only, SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.

RTTI-owned YoumuObject primary vtable `0x006C50BC`, slot 28 cell `0x006C50E4`,
points to this entry. The next slot 3C initializer cell `0x006C50F8` points to
`0x00543670`, immediately after the complete update payload. It is a separate
previously parked scope.

The callable range is `0x0053CEA0..0x005433F7`, 25944 bytes, SHA256
`c3334cf4f772931661dfddf7ffd6adb702b99aedf369809f11e8ec1d0171492e`.
The complete range through its switch metadata ends exclusively at `0x00543670`,
26576 bytes, SHA256
`4cc99136a6fc0fc7238c89bde5509d3504be026086b5f35a97cf219973a5911b`.
The raw traversal closes 6233 reachable instructions out of 6236 decoded,
49 RET 0 sites, 224 direct calls to 20 entries and 30 primary-vtable calls.
Every direct branch and switch destination stays inside the callable range;
there is no external direct tail jump. The three unreachable instructions
are alignment LEAs at `53EE2A`, `5420DA` and `542F29`, totaling 19 bytes.
They remain part of the physical comparison extent.

The prologue aligns ESP to eight bytes and allocates `0x48` bytes, saving
EBX/EBP/ESI/EDI below that frame. It keeps the ECX receiver in ESI. Do not copy
Remilia's smaller frame or assume its four-float parameter packets: Youmu's
first action already passes five floats. The working no-argument member view
has RET 0; the original source return type and full owner layout are unknown.

The metadata has no intervening gap or separator. Its 632 bytes partition as:

| Address | Contents |
| --- | --- |
| `5433F8` | 29 DWORD destinations |
| `54346C` | 200-byte remap for actions 800..999 |
| `543534` | 5 DWORD destinations |
| `543548` | 6 DWORD destinations |
| `543560` | 5 DWORD destinations |
| `543574` | 13 DWORD destinations |
| `5435A8` | 4 DWORD destinations |
| `5435B8` | 4 DWORD destinations |
| `5435C8` | 6 DWORD destinations |
| `5435E0` | 9 DWORD destinations |
| `543604` | 11 DWORD destinations |
| `543630` | 8 DWORD destinations |
| `543650` | 8 DWORD destinations |

Primary cases are 800,801,810,811,812,813,815,817,818,820,821,823,
848,850..857,899,900,901,902,930,980,999. All other remap entries
select the default continuation `5433EB`. Case 848 is physically after 899.
There is no 903 case. The audit emits all remap destinations, the exact call
sites and the independently inspected virtual slots 0C/14/1C/20.

## Callee interfaces under review

These are declaration-only working call views, not new helper implementation
or exact credit. The current ledgers already accept 17 of the 20 direct callees;
the two quantized trig lookups remain source-present, and `68A1A0` is compiler
conversion support. Call counts constrain the complete source review.

| Entry | Calls | Working view / evidence |
| --- | ---: | --- |
| `435160` | 18 | receiver+4, two floats, RET 8 |
| `45C030` | 13 | owner dispatch, unsigned index, RET4 |
| `64CCB0` | 58 | unparented spawn, seven stack words, RET 28 |
| `5575C0` | 8 | repeated emitter, three ints, AL result, RET 12 |
| `4063D0` | 10 | cosine lookup, float input, ST0 result |
| `4351C0` | 16 | frame continuation, AL result, RET 0 |
| `68A1A0` | 8 | compiler float-to-integer support |
| `4FC710` | 3 | bounds descriptor, four ints/three shorts, RET 28 |
| `435240` | 1 | effect code/two floats/direction/trailing, RET 20 |
| `5B0400` | 4 | relative-position helper, two ints, RET 8 |
| `4963A0` | 10 | six-counter conditional continuation, limit, RET4 |
| `4067D0` | 49 | RNG limit, integer cdecl result |
| `64CD00` | 4 | phase continuation, limit, RET4 |
| `406360` | 11 | sine lookup, float input, ST0 result |
| `406540` | 3 | atan2, two floats, ST0 result |
| `53CDF0` | 1 | owner-history record application, unsigned index, RET4 |
| `4E0BF0` | 1 | heading turn, three floats, RET 12 |
| `406580` | 3 | square float, float cdecl/ST0 result |
| `53CBC0` | 1 | ping-pong motion and periodic spawn, RET 0 |
| `435D60` | 2 | ECX receiver, no stack input, ST0 height, RET 0 |

Do not infer a bool domain for `4351C0`: it returns AL from a virtual callback
on its nonzero exit. Likewise, `64CCB0` forwards its complete direction DWORD
through a virtual manager call. A byte load at one call site does not prove
that changing all directions to byte parameters is safe. Each caller's
signed or unsigned extension must be preserved.

## Optional analysis hypothesis

IDA preflight still rejects the GUI's different executable SHA256
`10350095bcf95edb59e03bee9849a2dc8a7714b4927ad5909c569c550fce6822`.
No IDA data or writes are used.

A single direct Ghidra headless process ran readonly/noanalysis, CPU 0/nice10,
one CPU and 384MiB heap. Before decompilation it independently attested the
imported SHA256, PE image/entry/language/compiler and all four mapped sections,
then the complete raw callable hash above. Temporary entry/body and ABI views
were read back; root metadata was removed/restored in a rolled-back transaction.
All nine primary project-file hashes agree before and after. The initial pass
stopped because the working DB lacked the already accepted `406580` entry;
its transaction rolled back and project hashes remained unchanged. The second
pass added that target-bounded temporary view and completed. No new import or
analysis process was launched concurrently.

Decompiler output is only a hypothesis. It does not establish signedness, rounding,
callback read epochs or source lifetimes without instruction review.

## First complete source and early comparison

The complete manual compiling hypothesis is now retained in
`src/characters/youmu/YoumuObjectActionState.cpp/.hpp`, using numeric states,
typed offsets and declaration-only helpers. It includes all 28 non-default
actions plus the default continuation; it is not pasted decompiler output.
The durable role mapping is `YoumuObject_update_action_state`. The ledger
remains `identified`: further instruction/source-shape review is required
before selecting it in `implemented.csv`. There is no source-present or exact
credit from this checkpoint.

```sh
scripts/repo-python scripts/build.py --unit exact-first-youmu-object-update --compare --json
```

The build succeeds. Both strict comparison commands return 1 for the current
nonexact body; that expected result is separate from the mandatory CI gate.
The payload audit replays every section relocation, including any candidate
tail beyond the target length. It compares every byte, without masking or
rebasing jump destinations. Ten new literal keys are pinned to actual loads
and current target bytes; existing mappings and accepted source are unchanged.
A read-only inventory of all 515 cached accepted-unit objects finds these new
keys only in the mixed `gpt-web-reimu-object-action-state` object. A fresh build
and accepted-only replay retain its sole accepted member 4963A0 at 66/66 bytes,
SHA256 `ad12b782ed5fc99007456fc66a9615951cee34178850a308316409c5245bb156`.
Receipts are `new-literal-impact.json` and `affected-exact-replay.json`. This is
an affected-unit replay, not a new aggregate cold-total claim.

The first complete object was compared immediately:26800 emitted bytes,
canonical SHA256 `6ec1e75eb500a0c564d4744c2fb3a3b2d3147953f5e579c982bf94d2139b6dfa`.
Its 200-byte remap was already equal and 19 of 20 direct-callee counts agreed.
This exposed one duplicated virtual sequence-block call. Reviewing its target
edges showed that 857 must join 902's sequence transition and immediately return;
the first hypothesis incorrectly continued into frame advancement. The natural
shared exit restores 30 virtual calls and removes that semantic error.

The eight native 930/3 prefixes then rejected the positive-only bounds spelling
on NaN: the target continues into the frame callback, whereas the hypothesis
retired. Target 820 and both 930 movement-bound sequences use ordered outside
comparisons; those three locations are separately checked against their x87
flags/branches. The corrected hypothesis retains the target continuation.
Ghidra's positive-inside spelling was not reliable evidence for this behavior.

The first retained complete hypothesis had 26780 bytes, canonical SHA256
`cb35d0d8d48b2a2c942458a8584d1f783696440dfbe89b3ead331e40236c10cf`.
Formal and independent fresh-object payload audits reproduce it. The first
difference remains+8: frame `0x40` versus target `0x48`. There are 24446 unequal
byte positions including the 204-byte size difference; this is not a matching
percentage. Physical inventories remain:

| Property | Target | Hypothesis |
| --- | ---: | ---: |
| code/alignment before first destination table | 25944 | 26164 |
| metadata bytes | 632 | 616 |
| destination tables | 12 | 11 |
| RET sites | 49 | 57 |
| frame-advance calls 4351C0 | 16 | 13 |
| other 19 direct-callee counts | reviewed | all equal |
| virtual calls | 30 | 30 |
| action remap | 200 bytes | byte-equal |

The missing four-entry dispatch table belongs to 899's second identifier
switch. A finite control giving its period a separate local emits 26784 bytes,
SHA256 `32c2878cf104ece39a93ea195dac11eba199f1d8f2d7ece1fa20d33e70555ac1`,
and still has 11 tables/the same call-count differences. It is unselected.
This is not byte-neutral and does not close the original source/context question.
Do not repeat that same local-period spelling as a new experiment.

## Scoped native evidence and remaining work

The public native diagnostic executes original square/trig instructions up to
the first spawn or frame call. It injects no helper results, instructions or
transfers. Four explicit coordinate pairs use the mapped PE's zero-initialized
lookup fixture under both 53-bit and 64-bit x87 precision: boundary
`(0,50)`, just outside `(0.01,50)`, just inside `(0.01,49.99)` and quiet NaN.
Another three pairs use an axis lookup fixture: table 6FE8B0 index 0 is 1.0,
index 900 is 0.0, so actual cosine 0/sine0 instructions yield 1/0. With dx 1000,
dy 50 and 49.99 hit; the next representable float above 50 does not hit.
This avoids relying only on an uninitialized runtime lookup table. All 14
prefixes agree in boundary, owner bytes, helper trace, spawn arguments and
parameter bytes. This is not full-function execution proof.

Raw 930/3 stores the first squared value and square sum as double, then retains
the sine product across the cosine lookup. Those consumed values are expressed
as real locals. A clean negative control changes only the square-sum local
from double to float. Its canonical SHA256 is
`babbd384e787e080f6e5c369f45edaea5189f413262e8731da7afb27445ba1bd`.
It fails exactly 2 of the original 8 prefixes: `(0.01,50)` wrongly spawns under
both precision modes. It also fails the two axis-fixture prefixes with
dx 1000/dy just above 50: rounding the square sum before subtracting the projected
square causes a false hit. The extended result is 4/14 failures. The earlier
negative object also contained the now-rejected inside guard and is not the
isolated precision receipt.

Receipts under the build scope include `first-source-preview.json`,
`shared-block-exit-preview.json`, `outside-guards-preview.json`,
`separate-period-preview.json`, `formal.json`, `formal-payload.json`,
`formal-paths.json`, `cold-payload.json`, `cold-paths.json` and
`float-distance-only-negative-public-paths.json`.
The initial 8-prefix receipts are retained with a `-zero-` label; the public
commands now cover all 14 prefixes including the axis fixture.

## Finite controls, corrected expressions and parked hypothesis

The target frame-call memberships locate all three missing physical copies.
Target 813/852 share 53DBF9, but the candidate folds them into the main frame tail.
Target 811/820/850 retain 53D90E/53E394/53E87B, whereas the candidate shares one.
These memberships are CFG diagnostics that ignore branch predicates, not a
full execution-equivalence proof. A normal break exit for 813/852 and independent
negative post-frame return guards for 820/850 each reproduce the entire old
26780-byte `cb35d0d8...` payload. Both questions are closed absent new evidence;
do not repeat the same break/return or guard-polarity controls.

The 899 second switch has four target destinations, three pointing to one
120 assignment. Writing independent case 1/2/3 assignments, rather than stacked
labels, restores that fourth-entry table without changing any values or adding
behavior. Its separate control is 26796 bytes/SHA256
`3d93e5385b818fd66433e5788063f141ec991d3af9096bdd94cccbf01e4ae043`.
All 12 table lengths now agree:29,5,6,5,13,4,4,6,9,11,8,8. The metadata is 632 bytes
again. Destination byte equality is still required by the full comparator.

The whole-function operand review also catches two unsupported expressions:

- At 53D1F3 the cosine result feeds `FADD [this+374]` directly, with no intervening
  float store/reload. Removing the hypothesis's extra float cast recovers that
  flow. The independent control is 26784 bytes/SHA256
  `dc1d17832632c5a6345d2df04bfd3065577b86c9b814e961cc4b85777d5cc401`.
- At 540EEA the returned cosine is multiplied by `field11C*300`, then signed
  facing, then added to x. The hypothesis had multiplied facing into field11C
  first. The correction restores the target arithmetic instruction order;
  its independent control is 26800 bytes/SHA256
  `b26182f0dc837f5892e8077cf689ddc4d9a5fd49e2202c29181fb56f33370c8c`.
  It is retained for target-backed expression fidelity, not a smaller byte count.

The combined retained hypothesis is 26784 bytes/SHA256
`73359b445ada254b7454615891c98ab28be4bee943cd53d2668681dcfd3a5ec8`.
Formal and independent fresh-object audits agree. It remains nonexact+8,
with 24412 unequal positions including the 208-byte size difference. The frame
is still 0x40 versus 0x48, physical frame calls 13/16 and RETs57/49. All 12 table
lengths, all 200 remap bytes, the other 19 direct-callee counts and 30 virtual
calls survive. These inventories are diagnostics, not an exact claim.

The original 14 scoped 930 prefixes still pass. An additional four 900/0 prefixes
execute actual bounds publication, six-state/phase, cosine/sine/FTOL and atan2
instructions to the first spawn. They use a preallocated bounds descriptor,
axis lookup data, facing 1/FF and both x87 precisions. Boundary, owner, bounds,
helper trace, spawn arguments and payload bytes agree without injected returns
or edges.

The two byte-neutral frame controls and remaining stack/callback layout gap justify
parking this full hypothesis and selecting another complete authored representative.
It remains unselected in `implemented.csv` and absent from `matches.csv`: remaining
instruction/source/default-arm review is incomplete. Identifier values outside 0..3
reach target arms without explicit period/count assignment; their domain/default
behavior is still unknown. Original source, complete owner layout and original
TU/compiler ownership remain unknown. No standalone TU/LTCG impossibility is
established. Remilia 557690 stays parked.

## Independent trig return-width control

After the Tenshi transfer-width review, a fresh build of the retained complete
Youmu hypothesis reproduces 26784 bytes, SHA256
`73359b445ada254b7454615891c98ab28be4bee943cd53d2668681dcfd3a5ec8`,
24412 unmasked differences and the first mismatch at 53CEA8 (frame 40/48).
The native 406360/4063D0 exits load one float table entry into ST0. This does not
uniquely distinguish a source float return from an exactly promoted double
return; the existing public AngleLookup implementation is also a hypothesis.

A separate complete source/header control changes only the two local trig
return declarations from double to float. All 26784 canonical bytes, including
the tail tables, reproduce the retained payload SHA256 exactly. No public
source or relocation binding changes. This independently closes this width
question for the current caller and compiler context; do not repeat it without
new evidence. Baseline and override receipts are
`return-width-baseline-build.log`, `return-width-baseline-audit.json`, and
`trig-return-float-full-audit.json` in the existing build scope. The isolated
source/header/object remain in the corresponding private analysis/build scopes.

The status report's source=0 means no selection in implemented.csv. This root
already has a complete public compiling hypothesis and a closed raw CFG;
it must not be treated as an unwritten function. The remaining instruction,
default-domain, stack and physical-call-group questions stay parked. No new
source-present or exact credit is recorded.

## Actions 856 and 902 pre-random captures, 2026-11-05

Native `0x0053F09C..0x0053F0B2` captures facing and `X + 100.0` before
calling the Y-offset RNG in action 856. The analogous action 902 paths capture
X before their RNG at `0x005424F4..0x0054251D` and
`0x005425D0..0x005425FD`; the latter also reads Y before that call. The
previous source left these reads in spawn arguments, and the fresh pre-change
VC8 object made the random calls before reading X and facing. The source now
captures the native values before the corresponding calls, with QWORD X
storage. Action 902 also now captures `Y + 20.0` as QWORD before its RNG,
following `0x005423F1..0x0054241B`. These captures can affect behavior if a
call changes object state and avoid premature rounding.

Fresh VC8 emits the relevant QWORD store/call/subtract sequences at object
`0x216D..0x21CA`, `0x55D6..0x5600`, `0x573A..0x5754` and
`0x57FA..0x5814`; register and overall scheduling differences remain. The
25,944-byte callable remains nonexact from +8, candidate section tail is
26,800 bytes, and the source remains unselected. No exact credit is added.

## Action 813 paired pre-random captures, 2026-11-05

Native `0x00540293..0x00540310` reads facing and captures both `Y + 50.0`
and `50.0 + X` as QWORDs before the first of two RNG calls. The previous
source left both expressions in spawn arguments. It now captures facing and
both centers before those calls, then subtracts the Y and X random offsets in
native order. Fresh VC8 emits both QWORD stores before the first RNG at object
`0x33B6..0x33D4`. This is real callback-lifetime and rounding evidence, not
an artificial stack slot.

The fresh complete callable comparison now has the target's `0x48` frame;
the first mismatch moves from +8 to +34 (`0x0053CEC2`). Full unmasked payload
comparison still differs at 24,396 positions including length, with a 26,800
byte candidate section tail. The source remains unselected; no exact credit
is added. Receipts: `action813-captures-20261105.json` and
`action813-captures-audit-20261105.json` in the existing Youmu object scope.

## Action 899 trail argument timing, 2026-11-05

The three native trail paths `0x0053F6F3..0x0053F764`,
`0x00540814..0x00540885` and `0x00540945..0x005409B8` capture facing
before the first RNG, compute and store Y after that RNG, then call RNG again
and compute X. The earlier source left both coordinate expressions and facing
in call arguments; fresh pre-change VC8 read facing and computed Y after both
RNG calls. The three source paths now capture facing and compute Y and X in
native order. Fresh VC8 preserves those local read/call boundaries, including
Y before the second RNG, at object sites around `0x27D3`, `0x3932` and
`0x3A7E`. This is local timing evidence, not whole-root equivalence.

The candidate retains the native 0x48 frame and remains nonexact from +34;
the full payload has 24,432 unmasked differing positions including length and
a 26,816-byte section tail. The source remains unselected; no exact credit is
added. Focused receipts use the `action899-trails` prefix in the existing build
scope.

## Actions 857 and 902 pre-random Y, 2026-11-05

Native `0x0053F260..0x0053F2CB` and `0x005427F7..0x00542862`
capture the unsigned spawn-facing byte and rounded `Y + 50.0` before RNG 150,
then reload signed facing for the X expression after that call. The earlier
source left these expressions in spawn arguments; fresh pre-change VC8 read
both after RNG. Both paths now capture spawn-facing and Y first, call RNG,
then read the signed facing used in X. Fresh VC8 preserves those read/call
boundaries at object `0x2342..0x238C` and `0x5A0E..0x5A58`. These local
observations do not establish whole-root equivalence.

The native 0x48 frame remains matched; the callable remains nonexact from
+34 and the section tail is 26,816 bytes. The source remains unselected; no
exact credit is added. Receipts use `action857-902-height` in the existing
Youmu object build scope.

- Action 902 phase 5's first shot determines its layer, captures facing, and saves its Y coordinate before the RNG(100) call at target `0x542427..0x542491`. The X coordinate is computed after that call. The earlier single call expression left facing and Y to be read after RNG in the independently compiled candidate. Explicit source locals preserve the observed ordering. Focused rebuild shows those captures before RNG (`0x5701..0x5717`) and the X load afterward. The candidate remains non-exact: its frame grows from `0x48` to `0x50`, first mismatch is offset 8, and the candidate section tail is 27040 bytes against a 25944-byte target. This is a source-fidelity improvement, not an exact-match claim.
  A subsequent equivalent integer layer value (`1` or `255`) retains those captures at candidate `0x56FE..0x5714` while restoring the target's `0x48` frame. The first mismatch returns to offset 34; the 27024-byte candidate section tail is still non-exact.

## Actions 856, 901 and 902 packet speed rounding, 2026-11-05

Native `0x53EE6C`, `0x5419CE`, `0x541AEC`, `0x541FEC`, `0x54211C` and `0x542AD1` round the random product with double-promoted `0.1f` to float before adding the speed base. The four source expressions cover all six sites, including both expansions of the action 901 burst macro. Explicit float conversions restore that lifetime; focused VC8 output shows the six store/reload/add sequences at `0x1FFF`, `0x4C61`, `0x4D7F`, `0x52C4`, `0x53EF` and `0x5E14`. For the add-10 paths, valid RNG 42 yields approximately 14.20000076 rather than 14.19999981 previously. The 25944-byte root remains non-exact (candidate section tail 27072, first mismatch +34); no exact credit is claimed.

## Action 902 random X conversion, 2026-11-05

In phase 5, native `0x54245A..0x542481` converts RNG(100) to x87 and directly adds current X, then subtracts 50 and rounds the final coordinate to float. The previous candidate first stored and reloaded the converted roll as a float. A wider ordinary local now keeps the converted value through the X arithmetic; focused VC8 output at `0x5742..0x577B` adds X without that intermediate float spill. Existing facing, layer and Y snapshots are retained. A normal 0..99 roll is exactly representable as float, so this corrects the observed intermediate lifetime without claiming a normal-play numeric difference. The complete 25,944-byte root remains nonexact (candidate section tail 27,072, first mismatch +34); no exact-byte credit is claimed.

## Action 899 jitter conversion, 2026-11-05

The three 899 emission paths, including `0x53F6FC..0x53F754` and `0x540850..0x540875`, convert each RNG(50) result in x87, subtract 25, add the corresponding coordinate, and round only the resulting Y or X. The previous candidate stored each random integer conversion to float first. The three source sites now use ordinary wider locals for the two rolls; focused VC8 output keeps both conversions in x87 through the subtraction and coordinate addition, retaining the facing snapshot and Y-before-X random order. Rolls 0..49 are exactly representable as float, so no normal-play difference is claimed. The 25,944-byte root remains nonexact at +34 (candidate section tail 27,040); no exact-byte credit is added.

## Actions 857 and 902 horizontal offset, 2026-11-05

Native `0x53F285..0x53F2C0` and `0x54281C..0x542857` convert RNG(150) in x87, add 25, multiply by the post-RNG signed facing, then add X and round the coordinate. The old candidate first stored the roll as float. Both source paths now keep a wider ordinary roll local, retain the earlier spawn-facing and Y snapshots, and read signed facing after RNG. Focused VC8 output no longer emits the intermediate float spill. All normal 0..149 rolls are exactly representable as float, so no normal-play numeric difference is claimed. The complete 25,944-byte root remains nonexact at +34 (candidate section tail 27,024); no exact-byte credit is claimed.

## Actions 856 and 902 vertical random offset, 2026-11-05

At `0x53F0A9..0x53F0CF` and `0x542514..0x54253A`, the native path converts the first random integer directly in x87, adds current Y and then rounds the resulting coordinate, before drawing the second random value for X. The previous candidate spilled the converted integer to float before adding Y. Two ordinary wider roll locals now remove that intermediate spill; the candidate emits the direct add at `0x225C` and retains the facing and X-center snapshots and the Y-then-X random order. Normal 0..399/0..199 rolls are exactly representable as float, so no normal-play numeric change is claimed. The 25,944-byte root remains nonexact at +34 (candidate section tail 27,008); no exact-byte credit is claimed.

## Random integer conversion constants, 2026-11-05

The 11 wider roll locals introduced for actions 856, 857, 899 and 902 kept the desired no-spill x87 lifetime but converted unsigned integers with the double `2^32` correction. Native sites including `0x53F0B7..0x53F0C9`, `0x53F28F..0x53F2A8`, `0x53F6FD..0x53F710`, and `0x542522..0x542534` use the float correction instead. The source now expresses conversion through float while retaining each wider local. Fresh VC8 emits the float correction without forcing an intermediate float store before coordinate arithmetic; no double `2^32` corrections remain in this object. The bounded RNG values are exactly representable, so this does not establish a normal-play numeric difference. The complete 25,944-byte root remains nonexact at +34 (candidate section tail 27,008); no exact-byte credit is claimed.

## Action 848 phase dispatch (2026-11-06)

The target at `0x540CE5..0x540D24` sign-extends the phase and dispatches cases 0 and 1 through the characteristic two-arm switch sequence. Expressing the existing branches as an ordinary switch recovers that local `movsx`, two subtractions and branch order in the focused VC8 output, while preserving the default path and both owner-action guards. The complete candidate remains nonexact (27008-byte section tail, first mismatch +34); no exact credit is claimed.

The native two-case phase dispatches for actions 813 and 852 at `0x53DB25` and `0x53E93B` use the same signed switch lowering. Replacing the equivalent if/else chains with switches restores the local `movsx` and two-subtraction dispatch at both sites. The focused section tail is now 27004 bytes with first mismatch +34; the full function remains nonexact.

### Spawn-count gates

The original gates at `0x53FAB9` and `0x53FE77` branch when the signed count exceeds 10 and 17. Equivalent source comparisons recover both local compare and branch sequences, including their displacements. Integer behavior is unchanged; the 27,004-byte candidate remains non-exact.

## Action 823 phase 1 fade correction, 2026-11-06

The native phase table at `0x543534` maps phase 1 to `0x53E6FE`. After the scale update, frames at least 2 inspect byte `+0x113` at `0x53E760`: values below 15 retire the object; otherwise `0x53E76E..0x53E77E` subtracts 15 from bytes `+0x111`, `+0x112`, and `+0x113` before advancing the frame. The earlier source instead tested and decremented only `+0x113` by 20. The source now follows the native threshold, two color-byte updates, and alpha-byte update. This is a real behavior correction, including the retirement threshold.

A fresh complete comparison remains nonexact: the candidate section tail is 27,024
bytes and first differs at +34 against the 25,944-byte native callable. The
hypothesis remains unselected and earns no exact credit.

## Action 853 repeated phase-2 retirement, 2026-11-06

After `advance_frame`, native action 853 checks the frame counters and phase 1 at `0x53EB56..0x53EB80`. Its next check at `0x53EB86..0x53EBB7` compares phase against 2 and jumps to `0x53DAD9`: on equality it decrements `+0x330` at `0x53DADB`, then falls through to the shared check at `0x53DAE1..0x53DB17`, which checks phase 2 again and decrements it again. If the frame-counter conditions fail, the shared check rechecks those conditions and does not decrement. The previous source's final check instead used phase 3. It now reproduces the native phase-2 double decrement, without adding a phase-3 decrement. The separate decrement for a true `advance_frame` result remains unchanged.

A fresh full-root candidate is 27,020 bytes in its section tail, first mismatch +34
against the 25,944-byte callable. This behavior correction does not prove
whole-function equivalence; the hypothesis remains unselected and earns no exact
credit.

## Action 853 shared-tail correction, 2026-11-09

The final retirement guard in action 853 checks sequence **3**, not 2. The
previous hypothesis duplicated the sequence-2 guard, decrementing state +0x330
twice for sequence 2 and omitting its sequence-3 decrement when the animation
counters return to zero.

Native `0x53EAED` sets EBX to 3 before the frame helper. The explicit sequence-2
comparison at `0x53EBAF` enters the shared tail at `0x53DAD9`; its following
sequence comparison at `0x53DB0A` uses BX. The other action that owns this tail
arrives with different register values. A shared destination does not imply
identical constants for every incoming action. The corrected ordinary C++
changes only that final guard from 2 to 3.

Eight bounded whole-entry executions compare sequences 2/3 with zero/nonzero
post-increment timer and frame counters. They execute the real native frame
helper without mocked calls, check all 0x388 owner bytes, stack balance and
callee-saved registers. All fixed cases agree. The retained pre-fix object
fails the two reset-counter cases: starting at five, it leaves three for
sequence 2 and five for sequence 3, whereas native leaves four in both.
The fixtures exercise these integer states, not a full animation-resource or
whole-game execution claim.

The same change connects four existing common operations to their actual
`CharacterObjectRuntime` implementations, removing the local motion class and
three undefined frame/counter aliases. Complete native CFG propagation through
6,233 reachable instructions establishes all 48 relevant receivers: 18 motion
calls use owner +4; 16 frame calls, ten state-six calls and four phase calls use
the unchanged owner. The provider bodies remain exact at 57, 62, 66 and 73 bytes.

The provider-only intermediate preserves the complete 27,020-byte payload.
After the semantic correction, the source payload is 27,024 bytes, SHA256
`f8f4ccca336eb93a9cfde74bcbacf721dad064f45a77e24e55aed23283296002`.
The full target payload is still 26,576 bytes; the first mismatch remains +34.
All payload relocations are replayed, including the extra candidate tail.
The other 241 non-debug sections across four checked objects are unchanged.
The root remains an unselected, nonexact hypothesis, and no exact credit is
added. This semantic correction is retained despite increasing the byte gap.

No shared provider source, input-migration file or origin pin changes.

## Shared-tail follow-up, 2026-11-09

The other reviewed retirement tails do not need the action 853 correction.
Per-action constant propagation over the pinned native control-flow graph covers
all 28 primary actions and identifies 32 distinct writes that decrement `+0x330`;
each adds exactly -1. The reset-counter guards retain phase 1 for action 810,
phases 1/2 for 812, phase 3 for 815/857 and phase 9 for 902. In particular,
`0x53DB0A` compares against incoming BX=2 from 812 but BX=3 from 853. Keep that
caller-specific state when reasoning about the shared block.

Action 812 also intentionally tests its own phase zero twice. Native
`0x53DA39` tests the unchanged CX loaded from owner `+0x13E` at `0x53D97C`.
Only then does `0x53DA51` load the parent's phase and test 2/7. Changing that
second owner-phase-zero guard to phase two would introduce a semantic error.

The shared fade paths retain their different gates: 852/855 phase 1 retire at
alpha <=5; 856/901 phase 1 retire below 5; 902 phase 1 delays that latter fade
until its age/state gate opens. Eight full-entry native/candidate executions
check 856/901 at age 20 and 902 at ages 20/120, each with alpha 4/7 and phase 1.
All owner bytes through `+0x387`, frame-provider calls, stack balance and saved
registers agree. The actual frame provider executes; no calls are mocked.
These bounded cases and the constant facts justify leaving those paths alone,
not accepting the still-nonexact whole root.

The candidate is the unchanged 27,024-byte payload
`f8f4ccca336eb93a9cfde74bcbacf721dad064f45a77e24e55aed23283296002`.

## Action 813 and 818 fade boundaries, November 10

The next bounded review confirms the existing action-813 phase-0/1 and
818 phase-1 paths. At `0x53DB40`, `0x53DB84` and `0x53E0A7`, native alpha
thresholds are respectively 20, 8 and 10, with retirement strictly below the
threshold. The surviving paths update their different scale, rotation and
velocity fields before the shared movement/frame tail. Native qword constants
at `0x6C41D0`, `0x6C41D8` and `0x6C42B8` are float values promoted to double
(0.05f, 0.99f and 0.15f), agreeing with the existing source conversions.

Twelve whole-entry native/candidate executions cover alpha one below and exactly
at each threshold with x87 control words 0x27F and 0x37F. All 0x388 owner bytes,
actual frame-provider call traces, stack balance and saved registers agree.
The real native provider runs without mocked calls. These finite fade-boundary
fixtures justify retaining the current source, not whole-function equivalence.

A fresh complete payload comparison still reports 27,024 candidate bytes against
26,576 native bytes, with first mismatch +34. No source, ledger or exact-credit
change follows.

## MI typed-view rewrite and 2-hunk reduction (2026-11-30)

Applying the checked MI typed-view rewrite (`YoumuObjectActionState.hpp`/`.cpp`,
`signed char` `-1` fields, block-scoped `float fragments[3]` recovering frame
`0x48`) reduces `0x0053CEA0` to **29/30 cases exact** (`25,958` vs `25,944`
callable bytes, `+14 B`, 2 hunks in `case 930 c4` plus the shifted remap offset
in the prolog).

Sole remaining diff: `case 930 c4` (`0x0054312C`) does not tail-merge its
14-byte `color_a_113 >= 10` tail (`mov al, [esi+0x113]; cmp al, 0xa; jb
0x53d955`) into `case 901 c3/c4` (`0x00541750`) because `c2.dll:0x10B307E0`
(`TryTailMerge`) requires `matched_cost + max(saved_bytes) > 20` on partial
blocks, and full-block folding of `sub al, 0xa` into `0x53dff3` bypasses
updating `saved_bytes`. Splitting `case 901 c3` and `c4` proves `case 930`
immediately hits 0 hunks once `901 c3` acquires `saved_bytes`, at the cost of a
partial `case 901 c3/c4` float-temp split (`+32 B`). Follow-up testing on
2026-12-01 also ruled out routing both `901` and `930` to a post-switch
`FRAME_EXIT()`: that merges the 14 B check at `-2 B` overall, but `930`
becomes the surviving host instead of `901` because `930` is at the head of
`L->preds`. Still nonexact; no exact credit is claimed.

## Shared fade controls and complete switch contract, 2026-12-02

The selected source remains the 25,958-byte callable / 26,592-byte payload
checkpoint, with the same missing 14-byte fold in action 930/phase 4. None of
the following controls is selected and no exact credit is added.

The raw target explicitly jumps from 0x54314C to the action-901 fade check at
0x541750. Expressing that shared edge as a C++ label inside the 901 switch
does not preserve it: VC8 duplicates the check again and changes other shared
exits (26,560-byte payload, 13 case-level hunks). A generic inline alpha-fade
helper at the two sites does reproduce action 930 and the target's total
25,944 callable / 26,576 payload bytes. However, it moves the 20-step fade
check from action 823 at 0x53E7A7 into action 901/phase 2, leaving four hunks.
Helper branch polarity and integer step width were neutral. Extending the
ordinary inline helper to the 20-step site outlines an unbound helper; forced
inlining restores the same four-hunk result. A label for the independently
observed 901-to-823 edge is also worse. No absent helper was assigned a target
address.

The earlier split-901 control suggested a separate float-home question. A
real shared `next_scale` temporary across phases 3 and 4 makes those duplicate
blocks merge exactly, but also restores the original failure to fold 930's
14-byte check. Routing one scale calculation through a small inline arithmetic
helper is byte-neutral. This ties the two residuals together: recovering the
901 float home alone re-enables the early full-block fold that loses the
`TryTailMerge` credit needed by 930. Another isolated case split or explicit
shared label is therefore not a sufficient fix.

The unit now additionally pins all **26,576 target payload bytes**: 25,944
callable bytes, 108 destination DWORDs in 12 tables, and the 200-byte top-level
index map. Payload SHA-256 is
`4cc99136a6fc0fc7238c89bde5509d3504be026086b5f35a97cf219973a5911b`.
All switch bytes must pass the existing strict COFF relocation/CFG verifier
before any future acceptance; callable ownership remains 25,944 bytes.

Current complete failed comparison: `build/youmu-shared-fade-work/final.json`.
Trial sources, reports and per-case diagnostics are in the same private build
directory. The source remains absent from `implemented.csv` and `matches.csv`.

## Exact-operand audit confirms one residual, 2026-12-03

`casediff` normalizes branch targets, so it could hide tail-merge host
differences, as it did in Udonge. An exact-operand diff of the current object
was therefore run, with case 930's +14-byte tail shift removed. It shows **no
other difference**: every case before 930 uses the same branch targets and
hosts as the target. The target's `0x53DFF3` (`sub al, 0xa` fade tail) has one
reference, from 901 phase 3/4; the build adds a second one from 930 phase 4.
930's inner table maps phase 5 to the shared frame exit `0x53DFFB`, so no
hidden `case 5:` shares the fade.

The decision is made in `FgDoCommonTailMerge` (`0x10B307E0`). It sums the
encoded sizes of the matched suffix, using `decode` and stopping once the sum
reaches 20 under `/O2`. It adds the larger `saved_bytes` word (`+0x1C`) of the
two jumps and merges only when the total exceeds 20 (`0x10B30B74`).
`FgTryCommonTailMerge` clears every predecessor's `saved_bytes` at the start of
each label, so the 14-byte check (`mov al` 6 + `cmp al` 2 + `jb rel32` 6) can
only merge after an earlier partial merge of the same label's predecessors has
given 901 or 930 at least 7 saved bytes. The next step is to trace which
predecessors that label has when the pair is compared.

A threshold trace at `0x10B30B74` (`build/udonge-headmerge-work/thr2.gdb`)
gives the exact shortfall. In all three final-flow passes, the 901 phase 3/4
jump and the 930 phase 4 jump are compared only from `FgTryCommonTailMerge`
(caller `0x10B30789`). The label inside case 823's `sub al, 0xa` host has just
these two predecessors, both with `saved_bytes = 0`, and the matched suffix
totals **19** (`mov al` 6, `cmp al` 2, `jb rel32` 6, `jmp` 5). The merge needs
more than 20. Earlier in the same pass, 930's `sub al, 0xa; mov` part merges
into case 823's block at a total of 31 (`saved_bytes` 20). Each label visit
resets that value, so it never reaches the 901/930 comparison. The original
must therefore have compared this pair with at least 2 saved bytes. Either
the comparison came through a path that does not reset, or a third
predecessor of the same label merged first.

## Exact match, 2026-12-03

`YoumuObject_update_action_state @ 0x0053CEA0` is now **exact**: all 25,944
callable bytes and the full 26,576-byte payload (12 tables, 108 words, 200
index bytes; payload SHA-256 `4cc99136...`):

```sh
scripts/repo-python scripts/build.py --unit exact-first-youmu-object-update --compare --json
```

The fix changes two source lines in case 901:

```cpp
case 0: ... if(color_a_113>=15) color_a_113-=15; else if(color_a_113<15) RETIRE(); break;
case 2: ... if(time_counter_144<10) break; if(color_a_113>=20) color_a_113-=20; else RETIRE(); break;
```

Neither line changes the final instructions of its own phase. Both change the
**reference order** of 901's post-switch `FRAME_EXIT` label, and that order
decides the final-flow merges:

1. `FgTryCommonHeadMerge` (`0x10B30F00`) runs once at that label because the
   label follows `RADIAL_901`'s closing `RETIRE()`. It pairs the first two
   unconditional jumps whose last instruction matches, with no size
   threshold. With phase 0 first in the list, it took phase 0 with phase 3/4
   (both end `mov [esi+0x113], al`). That pulled phase 3/4 out of the later
   batch that merges every fade into case 823's 20-step host.
2. The redundant `else if(color_a_113<15)` is folded only in c2. The nested
   structure it leaves gives phase 0 a jump pad, so phase 0's jump is threaded
   later and moves to the end of the reference list. The head merge then
   takes phase 1 with phase 5 instead.
3. The original phase-2 nesting (`if(time>=10){...} break;`) had the same
   effect and moved phase 2 *behind* phase 3/4. With the early `break`,
   phase 2 comes first, so case 823's block gains 20 saved bytes before it
   meets phase 3/4. Phase 3/4 and 930 phase 4 therefore both keep their own
   `sub al, 0xa`, and their checks merge at 21 bytes with 901 as host.

Bounded gdb controls reproduced the target before the source was found.
Vetoing the phase-0 head merges, or all head merges at that label, in the
early-break build gives the exact bytes. Reproduce with
`build/udonge-headmerge-work/{vetochm2,vetochm4,cascade,labels3}.gdb` and
`ysweep.py`. Cast, `FADE` `do/while(0)`, `if(1)`, inner `default:` and
per-case `FRAME_EXIT()` variants are byte-neutral or worse.
