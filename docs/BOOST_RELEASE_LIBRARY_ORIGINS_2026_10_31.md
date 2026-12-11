# Original Boost release assertion configuration

The unchanged, hash-verified Boost 1.40 narrow instance source now supplies
50 additional library-origin bodies /20912 bytes under the ordinary NDEBUG
release configuration. This is library provenance, not authored game progress.
The original header closure, license, instances.cpp and compiler are unchanged.
No library implementation, target instruction or checker threshold is edited.

Canonical target SHA-256:
56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e.

## Independent reason for this configuration

The old assertion-enabled do_assign source emits 466 bytes. Direct source/native
inspection identifies two extra 27-byte shared_ptr assertion paths, each ending
in _wassert, absent from the native 412-byte function. These are genuine original
BOOST_ASSERT checks of a non-null shared pointer, not unknown game behavior.
Defining standard NDEBUG before the original includes removes those 54 bytes
through the vendor's intended configuration and reproduces the whole native
function. No guards are removed by editing a body or copying code bytes.

This proves that the standard release assertion policy reproduces these
observed bodies. It does not uniquely establish the original macro spelling,
Boost release number, or the configuration of every application TU. Other
supported assertion-control macros can have equivalent effects. Existing
assertion-enabled reference probes and their accepted evidence remain intact.
VC8 checked-container validation is not disabled: all invalid-parameter calls
in the literal/set matcher witnesses remain and are canonically compared.

## Reproducible source and verification contract

scripts/probes/BoostRegexReleaseInstancesOrigin.cpp contains only the NDEBUG
configuration and inclusion of the unchanged original narrow instances.cpp.
The upstream verifier accepts this explicit second wrapper alongside the
original wrapper; both still require the sole pinned header directory and
byte/hash/Git-blob verification of the same original CPP. Arbitrary wrappers,
missing header selection, altered original sources and unpinned extra headers
remain rejected. The added test verifies original-instance checking is not
skipped by the release selection. Builds perform no network fetch.

The source/configuration is isolated to this new probe. It is not a global
compiler flag change and does not disable assertions in existing game source.

## Full library provenance and canonical witnesses

The fresh object yields 49 complete fingerprint hit sets covering 50 previously
reviewed physical bodies. The rule recompiles the original source and checks
those complete hit sets across all 4027 candidates, all target body hashes,
minimum non-relocated coverage 0.70 and at least 24 unmasked bytes. One 39-byte
equivalence group contains both 6A8790 and 6A9600; it establishes the Boost traits
forwarding family, not a unique original method/template name at either address.
Only find_imp6B3420/694 has one original trailing CC; the following native byte
is also CC, under the existing maximum-one-byte alignment gate. No callable
instruction or remote tail is discarded.

Separately, four complete canonical replays resolve every relocation:

-6B4430 do_assign,412 bytes.
-6A0B30 recursive w32 traits isctype,133 bytes.
-6A1AE0 match_literal,224 bytes.
-6A24E0 match_set,146 bytes.

These 915 bytes are library witnesses only. do_assign's full 27-byte native
handler entry and the actual basic_regex_implementation primary vtable/RTTI
are pinned; no independent full-remote-EH claim is made for this COFF witness.
Its original empty shared-from-this hook resolves to an already shared RET
body; no new origin or credit is inferred for that shared address.

## Focused regressions and accounting

All nine connect-unit functions freshly pass (application 827 plus eight
library witnesses 1116), as do the original three narrow witnesses 120 bytes.
All six prior Boost/std origin rules,191 physical bodies, are freshly
revalidated with no errors. Unrelated census/native evidence is retained;
this is not a cold all-unit reconstruction replay. Default CI 211 and whitespace
checks pass.

The new origin rule is boost-release-library-106a, backed by
config/boost-release-library-origin-anchors.toml. The public canonical unit is
boost-regex-release-library-origin.

Excluded rises1658 to 1708 and review 576 to 526. Authored exact 1576 /448613 bytes,
source 1773, authored 1793 and mapped 1800 stay unchanged. Units 759. No authored
matches, partial native prefixes or duplicate source instantiations are counted.

The subsequent compact-switch follow-up also fully matches the two larger
parser envelopes, including their tables; see
[compact switch payloads](BOOST_COMPACT_SWITCH_PAYLOAD_2026_10_31.md).

## The two large `append_set` overloads

`0x006AB3F0` (3,427 bytes) follows the narrow `basic_regex_creator::append_set`
long-set (`mpl::false_`) path; `0x006AAC70` (1,918 bytes) follows the compact
set (`mpl::true_`) path. Both native CFGs close through `RET 8`. Their 78 and
46 direct calls, respectively, have the same order as the original Boost
1.40 release COFF instances. The long-set path includes three raw-buffer
resizes and four checked string inserts; the compact-set path has two
`isctype` calls and no such inserts. The collating transforms in both also
resolve to the already identified Boost traits family.

**Compile the unchanged release instances with `/EHs`, not `/EHsc`.**
The `c` option lets VC8 assume that C-linkage calls cannot throw. Removing
only that assumption reproduces both complete bodies: **3,427/3,427** and
**1,918/1,918**, with 81 and 49 relocation fields. The same object also
matches the handlers, FuncInfo, unwind tables and all sixteen cleanup
actions (242 and 178 EH bytes). Both entries are excluded as Boost code.
The existing release-instance unit stays on `/EHsc`; its older comparisons
use that context. `/Ob1` and RTM did not fix either set builder.

Run `scripts/repo-python scripts/build.py --unit boost-regex-checked-set-builders --compare --json`.
The separate EH replay is `build/boost-w32-current/continuation3-sets-eh.json`.

## The bracket-set parser and collation call chain

The same original instance object matches `parse_inner_set` at `0x006ADCD0`
(775 bytes), `get_next_set_literal` at `0x006AAA00` (615), and the Windows
`lookup_collatename` implementation at `0x006A6D20` (758). It also matches
the intervening `parse_set_literal` body at `0x006ADBA0` (300) and the
traits forwarder at `0x006A8790` (39). Both parsing branches reach that
forwarder; it calls the lookup implementation at `0x006A87AB`.

All 2,487 callable bytes and 61 relocation fields agree. The three EH
routines include six unwind actions and 341 native bytes; the other two
have no EH envelope. These are library witnesses, including the two already
identified helpers. See
`build/boost-w32-current/continuation4-set-parser-{formal,eh}.json`.
