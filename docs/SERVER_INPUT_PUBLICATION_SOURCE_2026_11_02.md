# Complete server input-frame publication source

## Use the packet assignment as the history sample

Initialize the signed history sample from the masked `current_07c`
assignment, then advance the sequence and snapshot the previous word.
VC8 now stores the masked AX to the field, keeps the same value in EBP
for history, and loads the previous word afterward. The two trim
comparison registers also match without changing the loop. The complete
`0x0044F9A0` body is **exact at 409/409 bytes**, including both tail
jumps. Placing the sequence update before the assignment expression still
leaves 47 differences. The exact sender, ACK and sampler in the same unit
all replay. See `build/goal-100/server/formal-exact.json` and
`build/goal-100/server-packet-publication-expression.log`.

## Earlier: share the outer leave, not the two sends

Keep one outer `leave()` after the branch. VC8 duplicates it into the
native fast and slow tail jumps and restores the final EBX reload. Give the
two output appends independent `short` values; their lifetimes do not
overlap, so VC8 reuses the native stack home for both. All bytes from the
second send at `0x0044FAAE` through the end now match. The complete
409-byte body has **53 differences**, confined to the first history
publication and the two trim comparisons. Both inlined pops match.

Passing the masked `short` directly to history had already restored EBP
for the sample and EBX for the trim zero, reducing the former 109
differences to 68 in a 407-byte body. Keep that change. The remaining
question is how to place the previous-word read after the packet stores
and recover the two trim comparison registers without losing the suffix.

The current and output temporaries share one four-byte stack home;
`previous_value` owns the other, both at their native offsets. In a
control that reads the previous word after storing the current one, the
native store/read order is already present after `Color`. However, the
current store still reads BP instead of AX, and the change also colors the
trim comparisons differently and moves the output stack homes. Do not trade
away the exact suffix to fix just the read order.

The focused unit still replays the exact 48-byte sender, 78-byte ACK and
162-byte sampler. See `build/goal-100/server/formal-53.json`,
`build/goal-100/server/stack-colors.log`, and the two `color-*.log` traces
in that directory. The traced objects reproduce the untraced payloads.

## Keep the publisher and adaptive sampling on the same server

The native primary table at `0x006C16EC` binds `0x0044F9A0` at slot `0x1C`
and `0x0044F550` at slot `0x34`. Declare both as virtual members of the same
partial server owner. The sampler now reads the packet's actual sequence
field rather than a duplicate view at `+0x98`.

The sampler still matches all 162 bytes; the two client peers also match.
The publisher's complete 407-byte candidate is unchanged. The link with the
real sampler, both senders, the critical-section methods and both VC8 deque
insertions reproduces the same publisher bytes and both outer-lock tail
exits. See `build/final-review/server-shared-owner-configured.json` and
`build/final-review/server-shared-adaptive-delay-cil.log`.

## Snapshot the sequence and send limit under the outer lock

The `InputWindow` record keeps the current sequence in ECX and the
backpressure limit in EAX, matching the early send path. Use the same
sequence snapshot for the increment and stage the previous history word
before the current one. The first **124 bytes** now match, and the candidate
has **109 differing positions in 407 common bytes**, down from 145. The
native body is 409 bytes.

The entire CFG still has nine direct calls, three virtual calls and two tail
jumps to `CriticalSectionWrapper::leave`. Both input stores keep their native
widths. The other three functions in the COFF unit remain exact. A scratch
LTCG link with the deque insertion calls outlined emits 408 bytes and 134
differences, so keep the COFF context for now. Next recover the release of
EBX after the early branch: the target uses EBP for the masked input and EBX
for the history-trim zero. See `build/server-publish-current/typed-window-{18,audit-18}.json`
and `linked-18.log` in the same directory.

Moving the outer lock pointer into a reference or a small receiver object
leaves the 407-byte candidate unchanged. Reusing a single deque reference
through both insertion and trimming instead shrinks it to 394 bytes and
moves the trim and send sites. An explicit guarded `do`/`while` preserves
the 407-byte body; writing a nested two-pop loop emits 397 bytes. Keep the
separate packet accesses and two direct pops while isolating the current
sample's register lifetime. See
`build/goal-21/server/{outer-lock-and-history,history-trim-pairs}.log`.

With the real Winsock sender and lock methods, but without the deque
insertion definitions, the CIL publisher emits 408 bytes and calls outer
`leave()` before returning instead of using the two native tail jumps.
Adding the pinned SDK `deque<short>::push_front` and `push_back` as CIL
inputs restores both tail jumps and exactly reproduces the selected 407-byte
COFF candidate, including all 109 common-byte differences. The SDK bodies
match 122 bytes at `0x0042A4B0` and 119 at `0x0042AA90`. The two senders
(548 and 464 bytes) and two lock methods (11 each) stay exact. See
`build/goal-21/server/PublisherRealSenderLockDequeCIL.{publisher,senders}.json`
and `build/goal-21/server/actual-sender-locks-deque-cil-replay.log`.

Keep both sends and the two addressable WORD values. Combining the sends
collapses the two native call sites, and grouping or aligning the WORDs
does not recover their native stack homes. See
`build/goal-21/server/{shared-send-flow,input-word-ownership}.log`.

A promoted reference for the masked sample reaches 409 bytes, but adds a
`MOVZX EAX,AX` before the sequence increment and still keeps the sample in
EBX. Copying the low words out of DWORD temporaries produces the same 269
unequal bytes. The selected short locals remain closer; matching the size
alone does not recover the native publication schedule. See
`build/final-review/server-history-card.log`.

## November 8: use real short values at deque boundaries

The publisher now passes actual `short` temporaries to `deque<short>` instead
of binding short references to `int` objects. The current input is still
masked to ten bits, and conversion of the previous unsigned word retains its
low sixteen bits under VC8. The two history values retain their separate
lifetimes; the current-value temporary is reused for the two output queues.
This removes four type-punning references without changing the packet layout,
queue order, virtual dispatch or lock policy.

The complete new candidate is 407 bytes versus the target's 409, with its first
difference at +23 in register allocation. Both closed CFGs retain nine direct
calls, three indirect calls, the 16-bit mask/current store, 32-bit sequence
store and two outer-lock tail exits. The earlier 404-byte source was also
nonexact.

A direct-conversion alternative without the two addressable value temporaries
produced 414 bytes and was not retained. Both alternatives and disassemblies
are in `.analysis/frontier-server-input-natural-20261108/`; complete canonical
comparisons are in `build/frontier-server-input-natural-20261108/`. The two
accepted same-TU roots remain exact (48 and 162 bytes), and the ACK tail keeps
its previous 78-byte candidate and mismatch. No new exact credit is claimed.

The CFG diagnostic now checks the full extracted candidate rather than
requiring the historical nonexact size of 404 bytes. Its existing call, field,
mask, return and tail-exit checks remain unchanged; all four contract tests
and the bounded real audit pass. Further exact work needs
evidence for the original value lifetimes or compiler context, rather than
source spelling or forced register choices.

## Original November 2 evidence

The retained natural implementation 44F9A0 is now formally selected and
registered as authored/source-present. Native CNetworkServer primary table
6C16EC, slot 1C at 6C1708, COL 6D803C and type descriptor 6E6904 establish the
callback's owner. The complete 409 bytes contain 128 instructions and two
external tail exits to CriticalSectionWrapper::leave at 40AC40.

Native SHA256:
`058dc706f51602a4bf33490d47d37a5efc93a394c31b303a8f058481571b3ca5`.
Source remains 404 bytes/127 instructions, SHA256:
`f4ddd799e5e14f58c423c098389859a6e781799519678b93be02e4d06f607862`.
First canonical difference+117 concerns input masking versus sequence update;
subsequent register/stack scheduling remains nonexact. No old source-spelling
or register-forcing lane was reopened.

## Recovered game policy

The outer critical section 48 guards sequence-distance backpressure and input
publication. When the unsigned distance exceeds signed delay+3 (converted to
unsigned for the comparison), the current packet is serialized/sent with
option 50, then the function tail-leaves the outer critical section.

Otherwise the input word at input 208+62 is masked to 10 bits, current 7C and
sequence 98 are published, previous/current values are pushed to historyA0,
and paired pop_back operations trim it to twice the outstanding sequence
distance. The packet is sent, adaptive-delay virtual slot 34 is invoked, and
critical sectionDC guards appending current/previous words to outputs 160/1DC.
The inner lock leaves normally and the outer lock leaves through the second
tail exit. No missing guard, retry or new error policy is added.

The only C++ change is correcting NetworkServerSend5View::send_server's
return declaration from int to void. The independently recovered real sender
416B60 has no meaningful EAX result on its inactive path, and this caller
discards the result. Actual five-word arguments/RET20 remain unchanged.
An explicit before/after build proves the entire 404-byte caller is identical.
The client result-sender view is not changed.

## Verification boundaries

`audit-server-input-publish.py` closes both complete CFGs, verifies nine direct
call sites, three indirect calls, both outgoing leave tails, the 16-bit input
mask/current store and 32-bit sequence publication. It replays the exact 162-byte
adaptive helper and its native slot 34 identity. Native send 548 and deque
push_front122/push_back119 stack cleanups are checked (RET 20/RET4); these are
not promoted to exact source/helper matches by this audit.

This is static CFG/call/field-width evidence, not runtime behavior, packet,
network, concurrency, lock or gameplay execution. No broad emulator matrix was
invented for this registration. Four contract tests reject missing calls,
incorrect tail exits/returns and wrong mask/publication widths. The unchanged
generic RTTI/full-body/call gate validates authored ownership; the full hash
covers outgoing tail bytes and the CFG audit verifies their destinations.
No generic gate was weakened or extended.

The same TU's accepted 48-byte client sender and 162-byte adaptive routine stay
exact. Its 78-byte ACK callback keeps the same 8-byte mismatch; all six guarded
ACK cases and the wrong-field negative rerun. The critical-section unit is
freshly exact. No other source/header or cold whole-corpus rebuild is needed.

## Accounting and evidence

One review row is now source-present/authored: source 1636, authored 1655,
mapped 1825, review 298. Excluded 2074, provisional 4027, units 812 and authored
exact 1427 /443604 bytes stay unchanged. matches.csv is untouched.

Reproduce with the existing gpt-web-network-primary-packet-continuation unit (full
comparison intentionally nonexact), audit-server-input-publish.py and
audit-client-ack-tail.py. Original pinned target only, serial CPU 0/nice10 work, no
IDA semantics or push.
