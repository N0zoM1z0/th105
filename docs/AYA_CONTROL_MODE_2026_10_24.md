# Aya control mode: complete source and parked shared-tail residual

> [!NOTE]
> **Status update (2026-12-02, commit `a1b398ab`):** `Aya_update_control_mode`
> (`0x00616800`) is now **canonically exact** (1,726/1,726 callable bytes;
> 2,004/2,004 full switch-payload bytes) in `gpt-web-aya-control-mode`. The note
> below preserves the earlier nonexact investigation.

## Result and reproduction

Aya Fighter primary slot `+0x5C @0x00616800` has complete reviewed source in
`src/characters/aya/AyaControlMode.cpp/.hpp`. The target owns **1726 callable
bytes /2004 complete emitted bytes**. Selected source emits 2020 complete bytes
and remains **nonexact** at `+0xA1 /0x006168A1`, an early return displacement
caused by downstream layout. Source-present credit is added; no exact/match
credit is added.

```sh
taskset -c 0 nice -n 10 python3 scripts/build.py \
  --unit gpt-web-aya-control-mode --compare --json
```

Both commands correctly return 1. The existing probe unit is updated rather
than duplicated. Full audit checks section-tail length and every byte while
replaying all 60 relocations (19 REL32 /41 DIR32), including both destination
tables beyond the callable body. Formal build/audit reproduce selected private
probe00. The formal object/provenance is retained privately. The pinned VC8
SP1 `/O2` profile remains unchanged.

Target callable SHA256:
`4057e185934195fa9ad11e7b4f28c71211539e099100c581f60c8f445bbc2be4`.
Target full SHA256:
`4c4dae9b6da375119d179c6b8a6525e569e5e8cf5787bee74cc1eb2efd2a86cd`.
Selected full canonical SHA256:
`81bede8d9b0e07a86bcc97ed981e8b5248f60aeaa0bf9ca15c943bdb7f380839`.

Declarations are pointer-only call views: never construct or embed them.
Existing slot 08/0C callees 45BFE0/45C390 support int returns and short/int
parameters. Declaration-only callees gain no implementation/exact credit.
Original complete owner layout, unused virtual signatures, source/TU identity
and the remaining local lifetime/partition context are unknown. No assembly,
copied byte arrays, inert locals, artificial padding, fake returns, ABI/register
forcing or compiler-profile search is used. Existing accepted sources/headers
and relocation bindings remain unchanged.

## Observed target boundary and ABI

Only original Japanese 1.06a SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`
is inspected. Existing RTTI evidence classifies this root as authored. Raw
primary vtable base 6C62D4 has slot 08=45BFE0, slot 0C=45C390, slot 58=6126E0 and
slot 5C cell 6C6330=616800. No new callee credit follows from these pointers.

Complete raw traversal closes **457 instructions**, **11 RET 0s**, **30 CALLs**,
all internal direct edges and all six table destinations. Direct calls are
4399C0 once,478E60 four times and 4067D0 fourteen times. Eleven more CALLs use
virtual action slot 08. The slot 58 load at 616E94 and restored receiver/epilogue
prove the one virtual CPU tail at 616E9F. No other unresolved external tail,
remote chunk or EH path remains in this bounded body.

Prologue reserves four bytes and saves EBX/ESI/EDI. EBX starts at-1 and is
repurposed to 1 in records 0/4; EDI holds 0. EBP is saved conditionally at 616B67,
after the records 8 initial-ready return, and holds 1 through that movement
family. The common return is physically inside the mode 0 region at 616C8C/
616C8D. Last RET 616EBD ends exclusively 616EBE; two-byte MOV EDI,EDI alignment
occupies 616EBE..616EBF. The three-entry table starts 616EC0, its 12-byte index
map 616ECC; the other three-entry table starts 616ED8 and its 240-byte map 616EE4.
Full payload ends exclusively 616FD4, followed by twelve INT3 bytes. No neighbor
bytes are included. Alignment and 276 metadata bytes earn no authored credit.

All constant widths/bits are independently pinned. Motion uses double 10 at
6D6EC0 and double 8 at 6C09A8, division by double80 at 6C0850, float 16 at 6C3CE8,
float.4 at 6C4480, float.5 at 6CD140 and float 640 at 6C0574. Unsigned RNG
conversion uses float 2^32 at 6D6EF8. Existing literal bindings suffice;
no relocation-ledger change or new literal override is necessary.

## Independently reviewed behavior

| Surface | Native behavior retained |
| --- | --- |
| Prefix |Decrement WORD768; clear DWORD724/728 and 6B4..6D0. Signed action 50..149 clears WORD76C/76A/766/768/764; action<=199 separately clears 76C/764. Signed 55A<1 returns before checked deque selection. |
| Records 0..3 |Ready state 0 selects 770 then 1. Positive-peer ready state 1 faces, stores negative unsigned RNG 20 horizontally and RNG 4+double 10 vertically, scale.5, selects 701 then 2 and returns. State 2 with nonpositive signed peer 170/174 writes 1; positive peer/ready selects 710 then 1 **without** a facing call. |
| Records 4..7 gate |Initial 770/1. Ready state 1 or 3 faces, consumes unsigned RNG 100, then re-reads state 1. RNG<=50 with state 1 selects 721 then 3. Other outcomes publish motion 701 then 2. Ready state 2 independently selects 720 then 1. |
| Records 4..7 motion |Horizontal is `(peer170.x-self.x)/double80` multiplied by signed facing. Vertical 16f and scale.4f precede 701. No positive-peer gate or random motion magnitude is invented for this family. |
| Records 8..11 entry |Initial 770/1 returns. Ready state 1 faces, publishes 2 **before**730 and returns. Ready state 2 faces and stores only the low word of RNG 3 at 76C, then tests modes 0/1/2. |
| Mode 0 backward |Ordered self x>=640/facing+1 or ordered x<=640/facingFF selects backward motion: negative unsigned RNG 8 minus double 10; vertical RNG 4+double 8; scale.5/action703 then 1. Unordered position falls through to the forward path. |
| Mode 0 forward /mode1 |Store vertical RNG 4+double 8 and scale.5 **before** calling RNG 8. Horizontal uses RNG 8+double 10, action 702 then 1. Both physical selector pairs are retained. |
| Mode 2 |Ordered x<=640 writes facing+1, elseFF. Each branch independently executes RNG 12+double 8 horizontally and RNG 4+double 8 vertically. Both vertical selector sites exist in the target. Scale.5/action702 then 1 follows; horizontal is not multiplied by facing. |
| Records 12..15 |Initial 770/1. Ready state 1 publishes 2 **before**740. There is no peer guard. |
| Records 248..255 |Conditional action0, then the actual slot 58 virtual tail. |
| Records 16..19 |Action 750 suppresses the store; otherwise DWORD728=750. This path does not call set_action. |

Readiness is action700-or0. Target-observed signed gates, unsigned 32 motion
conversion, signed facing, actual post-callback reads and double arithmetic
are retained. Physical code differences remain subject to complete canonical
comparison. There is no gameplay naming prerequisite or broad runtime matrix.

## Fresh full comparison and finite experiments

The retained source was an unselected probe. A fresh baseline emits 1988 bytes
and reproduces first+0xA1. Its source combines the mode 2 vertical random
expression after both facing branches, while raw target has two physical sites.
Full target review also establishes the actual double literal widths and
pointer-only call surfaces. That new evidence justifies a fresh complete body;
it does not justify repeating old guard/case-order controls unchanged.

| Probe | Evidence-backed question / complete result |
| --- | --- |
|00 selected|First newly reviewed complete source emits 2020 versus 2004. All 30 physical CALLs now agree:14 selectors/4 facing/1 deque/11 virtual. Frame/register saves, earlier motion and mode 2 operations agree; remaining differences are forward RNG conversion scheduling/sharing and the common callback/return's physical placement. |
|01 neutral|Capture each forward horizontal RNG as a consumed unsigned scalar before float conversion, reflecting native integer-result ownership. The full payload is byte-for-byte identical to 00. This does not establish an original scalar declaration. |
|02 rejected|Make both native forward-conversion and action 702 endpoints explicit, sharing a real unsigned result. VC8 merges a target-retained RNG 4/callback copy:13 selectors/10 virtual sites, full 1916. Fewer bytes do not mean improved matching. |
|03 rejected|Isolate just the action 702 shared endpoint, preserving 14 selector sites. It still merges that callback with the initial action tail, loses the conditional EBP lifetime and emits 10 virtual sites/full1996. The actual call topology is worse; the nearer size is not acceptance. |
|04 neutral|Split the state 2 gate into an early state return followed by the readiness branch, following the native guarded-region exit. It reproduces 00's entire 2020-byte payload. |

Keep source 00's ordinary structured body. The two neutral controls and rejected
shared-exit witnesses are retained; stop the bounded investigation and select
another complete family peer. Reopen only with new independent lifetime/TU/
partition evidence. There is no conclusion that LTCG is required, and no
partial-window match score or exact credit is assigned.

The target converts each forward RNG 8 result with FILD before the shared
stack cleanup/test at 616C61, then reaches action 702/common epilogue at 616C77/
616C7C. Selected source places that common callback after mode 2 and duplicates
part of mode 1's unsigned conversion. This explains the changed early return
displacement; it does not prove how to force original source ownership.

## Validation and retained evidence

IDA preflight rejects the different executable open in its GUI; no semantics
or writes from that session are used. One read-only Ghidra run independently
attests executable SHA/base/entry68B9D2, Windows x86 language/compiler and every
raw-backed section. A temporary raw-bounded1726-byte entry closes 457
instructions. Callee views/metadata are read back and rolled back; all nine
primary DB pins remain unchanged. Decompiled output corroborates raw facts
and is not pasted into source. Own Ghidra uses 384MiB/one CPU; compiles remain
serial CPU 0/nice10 with available memory/swap monitored.

Existing accepted headers/sources/flags/bindings stay unchanged. Source-present
total becomes 1528; configured graph remains 567 units/1535 functions. Exact ledger
totals stay 1399 functions/330507 callable bytes, with no aggregate cold replay
claim. Origin dispositions/denominator and selector 46/1028598 remain unchanged.
Continue remaining independently reviewed peers; previous parked controls stay
parked.
