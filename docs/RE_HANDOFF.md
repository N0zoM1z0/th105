# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md) and [shared tools](SHARED_TOOLS.md).
Use `gpt-6.2-sol: <summary>` for commits and keep compiler/analyzer jobs serial.

## Handoff state

`CollisionContext::resolve_general_attack_hit @ 0x0046BF80` matches
1,579/1,579. The explicit unboosted surface exit puts the common action
assignment at the native address. The 285-byte attack-candidate caller
also replays. See [the resolver note](GENERAL_HIT_RESOLVER_2026_10_27.md).

`NetworkWinsock_accept_connection @ 0x00415AB0` matches 223/223 plus
95 cleanup EH bytes. The shared guard restores both unwind calls; the
owner-first declaration lets VC8 recover ECX sender and EDX owner at the
real call from the receive switch. See [UDP acceptance](NETWORK_UDP_ACCEPT_2026_10_16.md).

`NetworkWinsock_receive_rejection @ 0x00415B90` matches 122/122 plus
79 cleanup EH bytes. Rooting the actual guard destructor preserves ECX,
and its 13-byte body also replays. The bounded receive switch proves the
call at `0x0041DAEA`; the loop and endpoint-list helper remain nonexact.
See [network rejection](NETWORK_REJECTION_FULL_EH_2026_11_01.md).

`Application_graphics_worker @ 0x004084F0` matches 401/401 including the
catch continuation, plus 126 handler and EH metadata bytes. Publishing the
already-created event inside the try and binding the actual wait function
recover the remaining differences in the frame-present link. The six render
primitives and three thread callbacks replayed.

Checked narrow-string `end() @ 0x0040FBF0` now compares 90/90 as an
excluded VC8 SDK member; the 257-byte range erase also replays. The real
CSV parser still has the wrong private receiver and frame. The separate
`end()` trial distinguishes its two native calls from the inlined default
case. See [CSV loading](CSV_FILE_LOADING_2026_10_29.md).

`InputStateTableStorage::add_tracked_key @ 0x0040A6C0` matches 202/202.
Align the real scan index and disable inlining only on the separately
instantiated VC8 byte-vector `insert`; whole-provider `/Ob0` passes its
receiver on the stack instead of EAX. The input update, four related
COFF functions and five template witnesses replayed. The scene bootstrap
caller remains nonexact.

`CGage` texture initialization at `0x0041B280` matches 360/360.
Separate texture-dimension outputs restore the native UV scratch homes.
All 16 accepted reader/design functions and nine template witnesses
replayed. The design loader itself remains nonexact.

`SystemEffectObjectManager_release_all_tracked @ 0x00436E60` matches
119/119. A const reference to the actual token restores the EAX load.
The exact specialized manager destructor and Scenario callers replayed.
The same shape gives 122/122 for shared effect release `0x0046EEB0`;
all thirteen accepted direct callers replayed. Roster release
`0x0056DA90` also matches 122/122, with 31 accepted callers replayed.

`SystemEffectObjectManager_update_and_prune @ 0x00456D70` matches
201/201. A const reference to the real token recovers the native
registers in the later checked-list erase. See
[the tracked update note](SYSTEM_EFFECT_TRACKED_UPDATE_2026_11_04.md).

`report_direct_input_error @ 0x0040D540` matches 22/22 through the real
mouse property-failure call. Scoped caller optimization keeps EAX as
the message argument. The five system-utility roots replayed; the
mouse initializer remains nonexact. See
[the reporter note](DIRECTINPUT_ERROR_REPORT_2026_11_04.md).

`PackageFileIndexNode::PackageFileIndexNode @ 0x0041B7F0` matches 84/84
through both registration calls. The aligned live hash keeps the path on
the stack; the size-oriented caller build retains both calls. Registration
itself remains nonexact. See
[the constructor note](PACKAGE_INDEX_NODE_CONSTRUCTOR_2026_11_04.md).

`commit_profile_ime_composition @ 0x0040E8B0` matches 383/383.
The final-byte pointer keeps the two Shift-JIS truncation paths distinct.
All six window/IME functions and the profile controller caller replayed;
the message handler still matches its 99 switch-table bytes.

`BattleInfoRecordF8::update_runtime_46ff30 @ 0x0046FF30` matches
2,005/2,005. One fighter pointer serves both the state check and the
checked deque access, restoring the native head/count load order.
All three deque checks and both exact InfoManager callers replayed.
See [the HUD update note](BATTLE_INFO_RECORD_UPDATE_SOURCE_2026_11_04.md).

`start_text_render @ 0x004119A0` matches 291/291 through its real
renderer call. A const reference to the HWND slot preserves font-handle
publication before the window read. The native font routines and
text-texture creation bodies replayed. See
[the font begin note](TEXT_FONT_BEGIN_CONTEXT_2026_10_22.md).

`D3DBackend::~D3DBackend @ 0x00414770` matches 103/103 plus all 101
cleanup EH bytes. Compiling the existing COM shutdown separately
preserves the call at `0x004147A2`; same-input LTCG inlined it.
`exact-first-d3d-backend-lifetime` also replays the 131-byte constructor,
CRT initializer and atexit callback for the same 440-byte global.

`run_bgm_loading_worker @ 0x00403CE0` matches 461/461 in the real
stream/provider graph. References to the three token lists recover
native scheduling. All 15 calls and 30 data references replay.
See [the loading worker note](BGM_LOADING_WORKER_2026_10_30.md).
The start control with separate volume and ordinary ECX handoff matches
the call scheduling but still differs in its frame, gain slot and first
resource check. See [the start comparison](BGM_PLAYBACK_WORKER_2026_10_31.md#stream-start-calls-directsound-directly).

`BgmAllocationServiceView::allocate_handle @ 0x004036C0` matches 28/28
in the BGM service lifetime unit. The same out-of-line checked accessor
that solves release also recovers the acquisition receiver in EDI.
Acquisition `0x004040D0` also matches 401/401 plus 79 cleanup bytes
with the separate checked list erase and explicit generation read.
The 89-byte stream constructor replays through both calls in the
exact allocator. See [the allocation note](BGM_ALLOCATION_CONTRACT_2026_10_29.md).

`BgmAllocationManager50::release @ 0x00404270` matches 184/184 through all
three calls from exact shutdown. The checked vector accessor remains out
of line and the aligned token copy restores the native frame. See
[the BGM release note](BGM_LOADING_WORKER_2026_10_30.md#exact-release-through-shutdown).

`CHandleManagerLookupView::lookup_token @ 0x00417800` matches 196/196
and 79/79 cleanup bytes in the wave-handle-gain unit. The genuine gain
caller stays exact. BGM lookup `0x00404330` also matches 196/196 and
the same 79-byte cleanup surface after decoding the two token words
in the master-gain graph. See [the handle lookup note](RESOURCE_HANDLE_TOKEN_2026_11_10.md).

`TitleResourceManager::create_text_texture @ 0x00404D00` matches 111/111.
Its private population backend at `0x004097A0` matches 270/270. Direct
value returns recover the wrapper's result lifetime, and the backend's
used aligned height leaves width on the stack. See
[the text texture note](TEXT_TEXTURE_RUNTIME_2026_10_21.md).

`WaveService::load_wave @ 0x00401AF0` is exact 224/224. The checked vector
accessor is compiled in a separate SDK CIL input, which recovers EDI for
the real acquisition call. Both resource-loader callers and the 91-byte SDK deque helper replayed.
`CHandleManager::acquire @ 0x00405090` is also exact 364/364 plus all
79 cleanup bytes through the wave caller. Keeping checked list erase in
a separate CIL input lets LTCG share its result slot with the other
branch's temporaries. See [the acquisition note](HANDLE_MANAGER_ACQUIRE_SOURCE_2026_11_04.md).

`BgmService::set_master_gain @ 0x00403A30` is exact 284/284. The aligned
gain input, direct clamp stores and scoped x87 controls recover the native
locked stream loop. Load-service, playback-worker and configuration audio
roots replayed. See [the BGM gain note](BGM_MASTER_GAIN_SOURCE_2026_11_03.md).

`WaveService::set_master_gain @ 0x00401C20` is exact 192/192. An aligned
gain input and direct member assignments in the clamp branches recover
the native x87 store order and conversion call. Both configuration audio
helpers replayed. See [the master gain note](WAVE_MASTER_GAIN_SOURCE_2026_11_03.md).

`BgmStreamView::transition @ 0x00402B70` is exact 153/153 through the
exact fade caller. Its immediate path uses an aligned copy of the actual
gain input, which VC8 eliminates while keeping the native frame. Both
service callers replayed unchanged. See [the transition note](BGM_TRANSITION_SOURCE_2026_11_03.md).

`WaveService::set_handle_gain @ 0x00401CE0` is exact 109/109. An aligned
copy of the real gain input is optimized back to the argument while
retaining the native 8-byte frame alignment. Both configuration audio
helpers remain exact. See [the gain note](WAVE_HANDLE_GAIN_SOURCE_2026_11_03.md).

`CsvReader::advance_row @ 0x0040F680` matches 167/167. Out-of-line SDK
dereference `0x0040F950` matches 62/62 with its private EDI receiver in
`exact-first-csv-advance-row`. The const instantiation is separate so the
existing field readers keep their inlined accesses. All three older reader
roots and the weather initializer replayed exactly.

`parse_script_line @ 0x00405930` matches 399/399 plus all 79 cleanup bytes.
A private link, one shared append block and an ordinary-COFF SDK string
comparator recover the frame, stack-slot reuse and EDI map-find ABI. The
checked map and deque helpers also match but are compiler-owned. All 15
prior roots in the affected CSV unit replayed exactly; see
[the parser note](SCRIPT_ARRAY_LIFETIMES_2026_10_31.md#the-line-parser-is-byte-exact).

`CScript::clear_commands @ 0x004056C0` is exact 170/170. A separate SDK
tree increment and const-iterator traversal recover the native stack frame
and store order. The increment at `0x004061F0` is also exact at 97/97 but
remains compiler-generated. The destructor and pending cleanup still match.
See [the factory cleanup note](SCRIPT_MAP_TIDY_ORIGIN_2026_11_04.md#factory-cleanup-and-checked-iteration).

`CScript::next_command @ 0x00405AC0` is exact 104/104. A separate `/Ob0`
SDK instantiation retains its checked deque dereference, which LTCG passes
in EAX and also matches at 73/73. The helper remains compiler-generated.
The timeline loader and Scenario label selection replayed exactly. See
[the cursor note](SCRIPT_NEXT_COMMAND_SOURCE_2026_11_04.md#byte-exact-cursor-and-sdk-dereference).

`linear_gain_to_ds_volume @ 0x00418990` is canonical exact 103/103.
An aligned float input accounts for the native frame, while the VC8 SDK's
`log10(float)` overload naturally supplies both float round trips when its
definitions see the scoped FP controls and ordinary double `log10` call.
The nine previously accepted functions in the three affected linked BGM
units remain exact. See [the gain note](DIRECT_SOUND_VOLUME_SOURCE_INTEGRITY_2026_10_29.md).

`BgmBufferRuntime::set_volume @ 0x00401830` is canonical exact 19/19.
The playback-worker unit now verifies the separate volume CIL owner and all
three call sites in the private stream update. The worker remains exact
326/326. Stream update is still 958/native 943: its two explicit return
paths now fold to the native null test, leaving the aligned prologue and
seven epilogues in this CIL context. Stream start sets volume directly through
the native buffer guard and remains nonexact. See
[the playback note](BGM_PLAYBACK_WORKER_2026_10_31.md).

`CharacterSpellResources::clear_resources @ 0x004321A0` is exact at 5/5.
The normal destructor paths call it at `0x004619F0` and `0x00462F2F`
before destroying their checked deques. It delegates with the unchanged
receiver to the exact spell cleanup at `0x00433A80`. The separate source TU
keeps that call out of line; the two touched prefix offsets are asserted.

```bash
scripts/repo-python scripts/build.py --unit character-spell-resource-clear --compare --json
```

The existing quantized orientation lookups are now accepted: sine
`0x00406360` at 100/100 and cosine `0x004063D0` at 94/94. Both complete
bodies and the two integer lookup peers pass in
`cross-v106a-angle-lookup`. See [the orientation note](ANGLE_QUANTIZED_LOOKUP_2026_11_23.md)
for the strict-FP, aligned-local and signed-remainder source decisions.

The normal `IEffectManager` destructor at `0x0041FAA0` is exact 7/7 in
`cross-v106a-effect-manager-lifetimes`; all twelve previously accepted functions
in that unit also replay exactly. State 0 in the eight derived constructor and
destructor unwind maps reaches this body (for example `0x006B7180` in the
CSelect constructor's map at `0x006DD48C`). It restores the `0x006C07F4`
vptr without deleting the object. The vtable entry `0x0041FAB0` is a separate
scalar deleting wrapper. The existing inline base definition emits both the
inline restore in normal derived teardown and an out-of-line body for EH.

The normal `CNetworkWinsock` base destructor at `0x0041DDB0` is exact 7/7. Constructor/destructor unwind state 0 has cleanup
actions at `0x006BE1B0` and `0x006BE5B0`; both load the receiver and tail-jump
to this destructor. It writes the `0x006D6EA4` vptr and returns. The vtable
instead points to the separate scalar deleting wrapper at `0x0041DD90`.
The existing C++ destructor matches once the DIR32 binding attests the actual
first slot (`90 dd 41 00`), rather than the old incorrect trailing data.

```bash
scripts/repo-python scripts/build.py --unit network-winsock-base-destructor --compare --json
```

`GlobalBattlePairState::GlobalBattlePairState @ 0x00426B80` is exact 3/3.
The actual 0x6C-byte global definition emits the complete startup thunk
at `0x006BE950` and its `.CRT$XCU` pointer at `0x006C02DC`. The thunk remains
compiler-owned. The nine existing pair/controller/provider roots replayed
exact. See [battle camera ownership](BATTLE_PAIR_CAMERA_OWNER_2026_11_10.md#global-construction).

Two other focused controls remain nonexact: `0x0046FF30` keeps its two
head/count operand differences with an explicit iterator dereference; deque
subscript outlines a helper. `0x0041FAD0` keeps its three-instruction
scheduling residual with a named sprite reference; a closed CIL build with
the real sprite providers changes register allocation instead. The selected
source and match units for both are unchanged.

Preserve the pre-existing dirty `src/characters/SuikaControlMode.cpp` and `.hpp`,
`build/suika-control-work/`, `build/suika-control-current.json`, private worktrees,
analyzer projects and both game-specific Wine prefixes. See
[ARTIFACTS.md](ARTIFACTS.md) for retained inputs.

## Current scope: CScenarioData::update at 0x00458440

The interpreter remains unselected and nonexact. Both strict callable
comparisons resolve every root relocation and first differ at byte 81
(`0x00458491`, +`0x51`). Current results:

| Property | Target | Ordinary COFF | Closed source LTCG graph |
| --- | ---: | ---: | ---: |
| Stack allocation | `0x288` | `0x288` | `0x288` |
| Root output (bytes) | callable 6,121 | section 6,232 | callable 6,154 |
| Switch payload bytes | 6,216 | no acceptance | 6,248 |
| Saved receiver displacement at first mismatch | `0x40` | `0x30` | `0x30` |

The LTCG graph reaches 1,697 instructions, versus target's 1,690, with matching
216 direct / 14 indirect calls. Source RET0 / dispatch are `+0x1689` /
`+0x823`, target `+0x525` / `+0x83F`. The 23-way target table and alignment
remain pinned; a callable mismatch prevents a successful payload acceptance.

Next investigate stack packing and real object lifetimes. The ordinary VC8
listing identifies the source's saved receiver as `_this$GSCopy$`, the `/GS`
parameter copy. It is not an ordinary spill to replace with a shaped local.
The first source map iterator is at `esp+18/1C`, target `14/18`; its end-node
spill is `4C`, target `40`. Event / outgoing-string cleanup slots are
`ebp-254` / `ebp-290`, target `25C` / `288`; two concatenation slots are swapped.
All nine EH parents and both render cleanup slots agree.

All seven native scans pass `esp+14` to tree advance. Sharing a single source
scan iterator gives `esp+10`, frame `270` and wrong cleanup slots, so that
control is rejected. The exact 930-byte renderer resolved its own allocation
by reusing one iterator across two passes; that result alone does not resolve
this interpreter's different lifetime problem.

The source retains verified public string/iterator calls, local scans/finds,
typed input reads and the native case order. Five VC8 string probes are exact;
linked iterator advance is verified at 89 bytes with both actual root call
destinations. Growth uses the genuine 160-byte provider. The remote event
cleanup fragment at `426080` matches ten bytes and is not an independent
candidate. Library results add no authored credit. Character installation
`456EB0` is already exact at 598 bytes; old nonexact provider notes are obsolete.

## Evidence and reproduction

The [interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md) records the target
extents, source facts and useful failed controls. Current private evidence is in
`build/scenario-command-work/`:

- `current-standalone-compare.json`, `RootCompleteRelocations-compare.json`,
  `RootCompleteRelocations-eh-actions.json`, and `current-cil-facts.json`;
- `RootCompleteRelocations-commands.json`, `CurrentScenarioRoot.commands.json`,
  their real provider inputs and current `.obj/.dll/.map` outputs;
- `current-linked-iterator-boundary.json`,
  `current-container-callee-comparisons.json`, and `ScenarioStackListing.asm`.

```bash
scripts/repo-python scripts/build.py --unit vc8-scenario-render-node-origin --compare --json
scripts/repo-python scripts/build.py --unit vc8-scenario-string-operations-origin --compare --json
scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python build/scenario-command-work/build-native-text-map-provider.py
scripts/repo-python build/scenario-command-work/build-current-root.py
scripts/repo-python build/scenario-command-work/check-current-iterator-boundary.py
```

The root unit is a canonical ordinary-COFF probe. The private LTCG recipe uses
retained prebuilt providers and is a diagnostic graph, not a registered linked
acceptance unit. Do not clear its inputs under `build/match-units/`.
Use hash-attested raw PE evidence or attest a fresh Factory-native IDA session
before using its semantics. Shared headers and accepted consumers are unchanged;
their prior receipts remain valid. Generate aggregate progress from the ledgers.

## Retained CDesignBase::load frontier at 0x0040B000

The selected source still emits 2,644 callable bytes / 860 reachable instructions
and a 2,672-byte payload against native 2,666/2,696. Both cleanup funclets, the
rectangle-vector destructor and EH data are exact; the GS handler reflects an
eight-byte frame shortfall. Receiver allocation and list-tail sharing remain
open. The current [loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md) records
precise stack roles and reproduction commands.

New controls exclude the texture result-pointer view and separate CIL input
alone as explanations. In the split, matching the constructor COMDAT's FP
context restores the selected shape regardless of input order. An explicit
handle copy constructor leaves initialize nonexact and regresses the independent
728-byte caller to 744. That model is rejected. No source or exact ledger change
is retained from these controls.

Current selected evidence remains under `build/design-load-work/`:
`direct-number-current-compare.json`, `direct-number-current-diagnostic.json`,
`native-cleanup-regions.json`, `direct-number-instruction-order.json` and
`direct-number-consumer-replay.json`. The earlier 80-unit / 137-function replay
remains evidence for the unchanged container refactor. Generate exact totals
from the canonical ledgers with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
