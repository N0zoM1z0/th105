# KomachiObject pair-spawn call scheduling, 2026-10-02

> [!NOTE]
> **Resolved (2026-12-01, commit `72c150fa`)**: `KomachiObject_emit_owner_gated_object_826_pair`
> (`0x005F9350`) is now **canonical exact (205/205 bytes)**. The notes below are
> kept as historical investigation context. The function is now named
> `KomachiObject::spawn_burst_if_ordered`; see the
> [burst-order evidence](SEMANTIC_HISTORY.md#komachis-burst-command-applies-to-her-existing-objects).

The reviewed authored/source-present `KomachiObject_emit_owner_gated_object_826_pair @ 0x005F9350` belongs to the original Japanese TH10.5 v1.06a executable (SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`). Hash-attested raw PE traversal covers its complete 205-byte `[5F9350,5F941D)` callable as 61 instructions, two returns, zero unowned bytes and no external jumps; body SHA-256 is `ade0a75648d270ca0424ecdf4b2781ee916068eac0ac14d7452d9333721a94bb`. Its gate reads owner `+0x7A8`, then two virtual slot `+0x04` manager calls emit action 826 with the observed `{0,1,1}` and `{0,1,2}` float payloads.

A fresh `python3 scripts/build.py --unit cross-v106a-character-object-effects --compare --json` yields a 203-byte nonexact candidate against the 205-byte target. The first mismatch at `5F9365` is the branch displacement caused by later scheduling. At the first call, target `5F9371` copies the gate-loaded owner from `EAX` to `ECX`, then uses `EAX` for the payload pointer and facing byte; the candidate uses `EDX` for those values and retains the owner in `EAX`. Target pushes the constant argument 1 at `5F939A`, after loading the manager's virtual slot, while the candidate pushes it before completing the payload float stores. The target's second manager lookup similarly reloads owner into `EAX`, while the candidate uses `ECX`. This is a register/evaluation-order residual, not evidence of an omitted spawn.

Private `/GS` VC8 controls tested an explicit first manager-call expression using
the already evidenced owner `+0x658` field, a typed owner-view call expression, a
real payload-pointer local, a real facing local, an element-address spelling and
split payload initialization. None reached exact; both explicit-manager variants
fetch the manager too early, while the latter four controls retain the 203-byte
candidate and first mismatch. An early-return guard shrinks the body to 199 bytes
and changes the target branch form.

This narrows the first-call instruction residual. The accepted source, match unit and exact ledger remain unchanged. Original source grouping and compiler/TU context are unknown; further register-forcing or fabricated argument dependencies would not be supported by target evidence.
