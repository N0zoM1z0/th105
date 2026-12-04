# Font markup: complete checked-character comparison and live stack facts

## Direct SDK member in the font link

The real font owner/render CIL input now calls `std::string::at` directly
at all six color-nibble sites. VC8 specializes the member to the native
EAX string / EDI index / RET0 entry. Its full 33-byte body matches
`0x00412920`, including the rebound `std::_String_base::_Xran` call.
The linked reference goes through the typed MSVCP80 import thunk; the
target calls the pinned native runtime body at `0x00665B33`.

The change from the local wrapper to the SDK member preserves the entire
1,602-byte **linked candidate**, after rebinding 60 REL32 and 12 HIGHLOW
fields, and preserves its handler, three cleanup actions and EH tables.
The standalone COFF member instead emits 44 bytes with ECX, one stack
argument and `RET 4`, so that diagnostic keeps the file-local wrapper and
the closer 1,744-byte parser (516 differences). Neither parser matches
the original. The same exact helper can be emitted by the library member
or the wrapper; that ambiguity keeps its origin in review.

Rebuild `gpt-web-text-font-color-linked` and see
`build/font-markup-work/sol164-checked-member-proof.json` for the body and
all six edges. The accepted font leaves and the text-texture caller and
backend replayed without changes.

## SDK string equality at 0x00412A20

The markup parser's five C-string equality calls use the actual VC8
`std::operator==(std::string const &, char const *)`. The emitted overload
matches all 53 bytes, including the call to `string::compare` at
`0x00405C00`. Both profile-menu states now use the same operator on their
real string members. Their calls at `0x0044CB05` and `0x0044D081` stay at the
native addresses and both complete functions remain exact.

This replaces the formerly authored `string28_equals_c_string` wrapper
with its SDK provider in `gpt-web-text-font-render`. The former wrapper's
three comparison anchors still replay from an explicit SDK instantiation.
The helper moves out of authored accounting, without losing its exact
comparison. See `sol202-native-formal.json`, `sol202-equality-edges.txt` and
`sol202-anchors.txt` in `build/font-markup-work/`.

## Standalone comparison

The real checked-character operation called by markup 411FA0 reproduces
**all 33 bytes /14 instructions at 412920**, canonical SHA256
`9a726759df76947994237e1bf64c917c2581fbfe91fbc4e851c9b7076940121a`.
It is configured in the same font-render unit and has six actual parent calls.
The candidate is identified but its origin remains review: no authored mapping,
source-present entry, matches row or progress credit is added.

Parent source is now 1728/455, canonical
`a3c2e09c65e0af2c63da0a20950896721a938a3299bc3cf12b4ed600f99296ff`, versus
target 1744/463. It remains nonexact 411FB0/+16, frame 788 versus 796. Native
EDX font/ECX height output/two-stack-word/RET8 entry is retained. Ten other
complete font bodies are unchanged, including the 323-byte render caller.

Only original Japanese TH10.5 v1.06a SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`
is analyzed. Required target/status/tracking preflights pass. IDA rejects its
wrong open image, so this work uses the hash-attested raw PE and compiler output.

## Observed operation, source model and ownership limit

The complete target helper saves ESI, takes native string in EAX and unsigned
index in EDI, compares size 14 against index, calls the native range-error
function on failure, chooses SSO 4 or heap-pointer4 using capacity 18, and returns
the character address in EAX. Both normal paths restore ESI and RET without
stack arguments. All 33 bytes are reachable; there is no EH frame, internal
alignment, data relocation, cropped tail or copied implementation.

The only direct callers in tracked main instruction streams are the six
markup hex-character accesses. A real typed file-local operation
`return text->at(index);` through the unmodified pinned VC8 native header
naturally emits the complete target EAX/EDI body. Cdecl/stdcall controls emit
identical code and caller ABI. The selected C++ spelling is ordinary cdecl;
there is no fabricated fastcall declaration or register facade.

Previously, ordinary string-member calls used ECX plus a stack index in the
source parent. Those preparation sequences did not represent the target's
private EAX/EDI calls. The new operation preserves the observed checked access,
including the failure boundary, while retaining all six real calls under the
existing local O2/Ob1 profile. No original wrapper name/type/TU is established.

The original function could be an authored wrapper around this native operation
or a compiler-specialized library method. The library skill explicitly says
to “Leave the row in review when evidence cannot distinguish authored code
from a library”. That [stop rule](../.agents/skills/th105-library/SKILL.md)
applies to origin/credit here. Native operation equality alone does not resolve
that ownership question. Upstream source is neither copied nor modified.

`functions.csv` records the provisional role, complete boundary, ABI and
evidence; `reccmp-functions.csv`, `implemented.csv`, `matches.csv` and the
unknown origin row stay unchanged. The manifest gains one diagnostic function
(538 units /1507 configured functions), with the original three accepted
font leaves retained. A zero-difference function report in a mixed unit is not automatic
authored acceptance.

## Runtime identity checked beyond the old IDA label

The target 412928 call reaches 665B33. It is a complete 63-byte native range-error
body, rather than an import thunk. The old runtime exclusion rule relied only
on IDA names. Fresh corroboration uses pinned VC8 SP1:

The existing two-function runtime rule now requires full target body hashes
and documents this archive/literal/RTTI evidence. Its classification/counts do
not change. This is positive runtime identity corroboration, not a canonical
full EH/metadata comparison or actual C++ exception execution. No runtime exact
or new exclusion credit is claimed.

```bash
python3 scripts/extract-msvc-library-object.py --library libcpmt \
  --object string.obj --output build/font-markup-stack-20261021/vc8-string.obj
```

## Stack values and bounded execution

Six actual parent runs (br, ruby-close and color on both sides) retain fixed
frame stack reads/writes and call checkpoints. Target preserves original token
length on stack and length+1 in EBP; source caches length+1 and keeps original
length in EBP during allocation. At strncpy_s, pending outgoing arguments are
16 versus 20 bytes because source delays cleaning the allocation argument.
Token context and later color bytes occupy different reused slots. These are
observed value/lifetime differences; vacant slots do not prove extra fields or
an original sizeof. No frame filler or unproved type-size change is selected.

Two additional natural controls, implicit token conversion and a font-reference
parameter, both emit identical 1728-byte parent code. Neither explains the frame
residual. Source/target four-state EH graphs still agree; handler, funclet,
destructor-state and metadata differences remain unqualified.

All **92/92** independent actual-helper cases pass:27 normal SSO/heap character
references and 65 unsigned full-bit range boundaries. Checks cover return
address/byte, saved ESI/EDI, ESP and the scratch registers actually preserved by
the body. Invalid inputs stop at the actual Xran entry; they do not execute
platform exception construction or unwind runtime.

Only **2400 affected parent cases** replay: two valid hex colors, a short hex
token, a missing color argument and a missing terminator, crossed with the
previous dimension/state/string/output modes. All pass, executing real hex 45
and checked-character33, the latter 6720 times per side;480 cases reach the
native Xran boundary. The setter is loaded but not executed in this scope.
Other CRT/STL/font/color providers remain explicit observers.

Complete old/new instruction/CFG comparison proves 373 instruction pairs and 36
internal edges unchanged outside color-call setup and natural strlen-loop
alignment. All nonrelative instruction bytes outside that window agree; branch
destinations are checked against surviving control entries. That proves the
scope for retaining earlier br/ruby/accent evidence without repeating 8640
cases. The full render caller hash 99116ccc is unchanged, so its 280 cases are
not replayed. No GDI, actual throw/EH, allocation-failure, arbitrary-alias or
protected-page claim is made.

## Focused build, artifacts and next work

```bash
taskset -c 0 nice -n 10 python3 scripts/build.py \
  --unit gpt-web-text-font-render --compare --json
python3 scripts/function-origins.py --check
python3 scripts/validate-tracking.py --require-target
taskset -c 0 nice -n 10 python3 scripts/ci.py
git diff --check
```

The font command reports comparison_failed with eight nonexact functions,
three accepted exact leaves (setter 45/hex45/blend289) and the uncredited
checked-character33 comparison. All twelve extents resolve without failures.
Only this accepted unit rebuilds: no header/layout/profile/existing data alias,
other accepted unit definition or object partition changes. Manifest bookkeeping
changes its conservative global digest; other units' source/flags stay the same.
Ten prior full bodies,
including the 433-byte accent tail, are unchanged. Aggregate replay is separate;
authored exact counts and SVG remain unchanged.

Selected COFF, full canonical/target code, actual-call witness, stack/CFG/EH
facts, library packet and execution receipts remain under
`build/font-markup-stack-20261021/`. Private recipes/controls are under
`.analysis/font-markup-stack-20261021/`. Completed unselected outputs are
compressed only after per-file SHA256 archive readback; no binary/report is
committed.

Next: original-length/allocation-size lifetimes, outgoing stack cleanup,
destructor-state scheduling and the 8-byte frame residual. Glyph coordinate
ordering and Reimu 496540/nonexact49655F/+31 remain open.
