# Object helper controls and Komachi owner countdown

> [!NOTE]
> **Status update (2026-12-31):** `ReimuObject_dispatch_action_state_vslot28`
> (`0x00496540`, 39,853 bytes) is exact in
> `gpt-web-reimu-object-action-state`; `KomachiObject_spawn_burst_if_ordered`
> (`0x005F9350`, 205 bytes) is exact in
> `cross-v106a-character-object-effects`. The note below keeps the results and
> names of its own date.

This bounded follow-up selects **no new program source or exact function**.
ReimuObject496540 keeps CPPc79f3975/canonicalf903cc32 and remains nonexact at
49655F/+31. Komachi 5F9350 remains source-present:203 emitted bytes versus 205
target bytes. The new evidence narrows source/compiler hypotheses and records
the owner field's countdown-style accesses; it does not establish a compiler
or LTCG impossibility.

Only original Japanese 1.06a is used, SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Fresh target, tracking and source checks pass. IDA attestation still rejects
10350095...; no IDA semantics, Ghidra process or database/target patch is used.
All builds are serial, CPU 0/nice10. No native opaque return is synthesized.

## Komachi owner countdown accesses

The 205-byte5F9350 body is reclosed as 61 reachable instructions, two opaque
virtual calls, two RETs and no external jumps/unowned bytes. Three following
INT3 bytes independently isolate the callable end 5F941D. Target body SHA256:
`ade0a75648d270ca0424ecdf4b2781ee916068eac0ac14d7452d9333721a94bb`.

The actor's owner 348 has these observed m32 accesses at 7A8:

| Raw location | Observation |
| --- | --- |
|5E22DD..5E22FC, Komachi update prefix|Load/test signed value; JLE selects a zero store, otherwise subtract 1 and store.|
|5E7A23|Store integer 10.|
|5F66ED, reset 37-byte body|Store EAX after the preceding XOR EAX,EAX.|
|5F935C|The pair helper tests the same field for nonzero, without a signed-positive restriction.|

The update's owning vtable cell 6C608C contains 5E20E0; reset cell 6C60A8 contains
5F66D0. Reset remains an already accepted separate 37-byte function, not new
credit. The access pattern supports the existing signed 32-bit countdown view;
it does not uniquely prove an original C++ field name/type spelling or the
frequency with which the decrement path executes. Negative nonzero values
still take the pair helper's active branch. No pointer/container reinterpretation
is selected. `facts-summary.json` pins the four raw instruction windows and
both table cells; no decompiler statement is used as evidence.

## Ten complete pair-function controls

The unchanged effects CPP SHA256 is
`84f752768ab990d6d2a679f195d117dde3f3808d9eac0716706a33962e51e1f6`.
The formal unit `cross-v106a-character-object-effects` retains seven exact
functions at 43/35/77/450/82/27/78 bytes and the nonexact 203-byte pair helper.
Its complete canonical source body is
`7f4113329a590f9a751fc08c93fe75892676087cd4ae0ec750e7a5d96c4919f0`.
First mismatch 5F9365/+21 is a branch displacement, not missing gate logic.

Eight controls reproduce that entire 203-byte body unchanged:

* Owner view inheriting the checked Fighter prefix, with gate offset 7A8 kept.
* Object view inheriting the emitter prefix rather than embedding it at zero.
* Place the actual caller definition after its actual spawn provider.
* Use the existing native manager virtual interface, including narrow argument
  declarations, in both actual spawn wrappers.
* Use a private float-packet API/actual wrapper definitions instead of unsigned
  words. Both real wrappers still independently compare 78/77 bytes exact.
* Use a real 12-byte three-float packet record, with checked offsets/extent.
* Compile the unchanged full source with the installed VC8 RTM toolchain.
* Use a private typed-owner template prefix with the genuine spawn body and
  checked owner 348 offset. This is a bounded source model, not full original
  template/hierarchy recovery.

Two owner-member dispatch abstractions produce different 203-byte bodies but
remain nonexact, and both fetch the first manager too early. The native virtual
interface version restores the target's second owner/manager reload order.
The cached-slot version instead retains the baseline's ECX owner and
FLD-Y-before-manager order at that second call. Neither has fabricated behavior
or forced registers. Both remain unselected.

All seven accepted functions in the affected mixed object compare exact in
every control. No shared header, external binding, public signature, compiler
profile or accepted-unit source partition changes. The two additional accepted
effects-source units are unchanged and are not reissued as fresh results.
This is compiler/byte evidence; no new pair-helper runtime coverage or arbitrary
returning-manager/alias behavior is claimed. See the preceding
[call-scheduling record](KOMACHI_PAIR_CALL_SCHEDULING_2026_10_02.md).

## Quantized angle compiler discriminator

The raw Object-call census still finds 295 sine and 205 cosine calls spanning
all 15 roster Object roots. A fresh ordinary angle unit retains exact integer
lookups 34/30 and nonexact quantized providers 94/88 versus target 100/94.

Fresh RTM and SP1 compilations of the same retained alignment-discrimination
fixture use strict FP with its existing local exception setting. Their entire
121-byte aligned-index sine controls are identical after complete relocation
replay, canonical SHA256
`6f818bd7ef1d9988ce2c33998e3901e5ec7fe0162daa1370d0f5b3cdcad9929c`.
Both first differ at 4063B1/+51h: source magic remainder versus target IDIV.
This specific difference is not explained by switching these two compiler
versions on this source fixture. It does not rule out other truthful source,
profile or link-time contexts.

The RTM aligned-input absolute-value witness also compares 46/46 against 406330,
as the earlier SP1 witness did. It remains diagnostic: original alignment cause
and authored/library ownership are unresolved. No new origin, source-present,
match row or partial credit is added. Explicit alignment witnesses are not
promoted into production reconstruction source. See
[the original angle evidence](ANGLE_RATIO_EVIDENCE_2026_09_12.md).

## Reimu 908 arithmetic follow-up

Two further controls use the frozen selected root: explicitly widen both
addition operands to double before the float store, or write counter+heading
instead of heading+=counter. Both reproduce the entire 46160-byte canonical
f903cc32 body unchanged. The target's FLD-before-FILD/FADDP sequence is not
restored by either control. The preceding used-float snapshot was already
neutral in its own recorded epoch.

A consumed postdecrement with an odd-branch decrement emits 46176 bytes,
canonical 5c3bd9de, prefix 45308. It keeps the heading-before-counter store order
on the emitting path but splits the counter update into two physical sites;
target has one common word decrement. Its source still uses FILD/FADD-memory,
so it is unselected. RET-distance27 and call partition remain diagnostics;
no opaque post-wave continuation is executed for these trials. The same-TU
4963A0 helper independently remains 66/66 in all three controls.

## Retention and reproduction

Completed unselected products are archived only after per-file SHA256 readback;
manifests retain sizes and hashes. The pair-control archive reduces 261030 to 43742
bytes; the root-control archive reduces 2591358 to 328748 bytes. Baseline inputs,
canonical target, tools and primary databases are retained. No aggregate cold
replay, new percentage or new numerical regression claim is made for
byte-neutral/unselected sources.

```bash
# Expected exit1: seven exact effects functions and nonexact5F9350.
taskset -c 0 nice -n 10 python3 scripts/build.py \
  --unit cross-v106a-character-object-effects --compare --json
# Expected exit1: integer lookups exact; quantized helpers remain nonexact.
taskset -c 0 nice -n 10 python3 scripts/build.py \
  --unit cross-v106a-angle-lookup --compare --json
python3 scripts/validate-tracking.py --require-target
taskset -c 0 nice -n 10 python3 scripts/ci.py
git diff --check
```
