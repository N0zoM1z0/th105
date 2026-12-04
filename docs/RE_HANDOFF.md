# TH10.5 reconstruction handoff

Work against the original Japanese TH10.5 v1.06a only. The target SHA-256 is
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
[Generated progress](PROGRESS.md) and the ledgers distinguish reviewed
ownership, selected source and canonical exactness.

## Resume here

**Scenario interpreter `0x00458440`** is the largest known unmatched authored
function. Start with `src/battle/ScenarioCommandUpdate.cpp` and the
[interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md). The current
candidate has the native 6,121-byte callable and 6,216-byte payload, with
1,275 bytes still different. The local slot-activation and first control-word
send paths now match, as do the font and packed-color commands. Of the 23
switch destinations, only cases 1 and 2 are displaced. The first mismatch is
the saved deque head at `0x00458662`. Both locked pops now use the SDK's
checked const iterator and `pop_front()` without changing the payload or
unwind data. The second pop's cursor checks match; its mutation is four bytes
short because VC8 keeps zero and capacity in different registers. The outgoing string for
`install_character` also uses the wrong unwind receiver home. Keep the exact
77-byte append/search window while resolving those lifetimes. Switching Stand
or case 7 to the inline texture-result overload is byte-neutral; it does not
repeat the constructor fix below.

```sh
scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
```

Expect this comparison to fail until the full payload and cleanup match. The
latest replay is
`build/scenario-command-work/sol191-exact-first-scenario-command-update.json`.
The roster, character-wave, slot activation and stage/music calls target
their real providers. The nine slot accessor calls resolve on
`FighterPhaseContext`. The stage/music binding preserves the candidate
payload and EH. For a diagnostic link,
use the current CSV inputs with `build/scenario-command-work/sol-link-trial.py`.
[Local inputs](ARTIFACTS.md) lists what the link needs.

Other large open functions:

- **Design loader `0x0040B000`:** the guarded posttest object loop and
  explicit number-list insertion recover the four allocation calls, one
  shared growth call. Naming the sprite pivots restores both cleanup homes.
  Keeping the sign-extended gauge kind before reading the texture index
  restores the native 2,696-byte payload and the complete pre-dispatch block.
  Binding the number entry before the ID test aligns the final map and list
  calls. The same binding in the sprite case restores the spill order. The
  handle-vector insert provider `0x0040C8F0` matches all 628 body and 167 EH
  bytes with the native SDK allocator edge. The loader still differs by 1,353
  bytes, first at the saved receiver (`0x0040B04A`).
  Keep both cleanup homes while restoring that receiver and the per-case code.
  See the [loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).
- **Font markup `0x00411FA0` (1,744 bytes):** rebuilding line-break X before
  advancing Y leaves 516 differences. The frame is still four bytes short.
  Assigning into a default-constructed token string matches the GS handler
  in a control, but moves the deque home farther from native. The accent
  helper `0x00411DF0` has a closed 417-byte body with 218 differences;
  its glyph caller remains exact. The CIL parser now uses the real SDK
  `std::string::at` edge to the exact 33-byte helper `0x00412920` without
  changing its payload or EH. The linked renderer `0x00412670` recovers
  the native 326-byte extent and now differs by 80 bytes, first at its
  Shift-JIS range branch. See the [markup frame note](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md)
  and [renderer note](TEXT_FONT_PACKED_INPUT_2026_10_22.md).
- **Score load `0x0042F6F0` (1,672 bytes):** sharing the per-character loop
  index fixes the deduplication operand. Six SIB bytes remain in the inlined
  vector clear. The actual SDK insertion chain through `0x0042DFC0`,
  `0x0042DF10` and `0x0042DBE0` matches all bodies and the insert's 167 EH
  bytes. The writer and shared buffer cleanup remain exact. The exact defaults
  sibling's clear gives a control for recovering the address fold without
  replacing the SDK operation. See the [score note](SCORE_LOAD_2026_10_26.md).
- **Bitmap texture load `0x00409080` (1,106 bytes):** scoping the bitmap
  array to the DDS-failure path restores most of the base-image and mip loop
  bytes in place. The 1,100-byte candidate has 414 differences and exact EH.
  The first differing spill remains `0x004090CD`; the DDS result branch and
  square-capability/creation tail are next. See the
  [bitmap loader note](BITMAP_TEXTURE_LOADING_2026_10_30.md). Pixel upload
  `0x0041AE60` still has the native `0x10` frame and
  1,041-byte envelope, with 619 bytes still different. Its callable is one
  byte short; both index maps match and four of eight destinations agree.
  The related BMP palette reader `0x00419A60` is exact (1,047 body bytes,
  88 EH bytes). Keeping it unexported through the exact dispatcher
  `0x00408F70` restores the entry load order; both loop padding spans match.

Other linked blockers are the UDP endpoint list's owner/packet transport and
vector ABI ([`0x00415C10`](NETWORK_UDP_RECEIVE_HELPERS_2026_10_30.md)), the
CSV parser's caller-private EDI/RET0 and default-branch inlining
([`0x0040F200`](CSV_FILE_LOADING_2026_10_29.md)), and BGM stream start's aligned
frame and first resource check ([`0x00402A00`](BGM_PLAYBACK_WORKER_2026_10_31.md#stream-start-calls-directsound-directly)).

## Recent exact checkpoints

- **Fighter battle reset `0x00460200`:** 1,247 callable bytes and all 21
  relocations match. Naming the two `int` lookup keys removes the last 13
  register-encoding differences. The exact extended-reset caller and deque
  providers stayed exact. See the [reset note](FIGHTER_BATTLE_RESET_2026_10_27.md).
- **Profile deck constructor `0x0044AAC0`:** 2,136 callable and 380 remote
  cleanup/EH bytes match. The real inline texture-result overload fixes
  later register allocation even though the early loader call already
  compared equal. See the [constructor note](PROFILE_DECK_CONSTRUCTOR_2026_10_29.md).
- **BMP loader `0x00419FF0`:** 2,230 callable, 2,277 payload and 88 EH bytes
  match. The narrow reader link and four-entry palette groups recover the
  stack and spills; comparison includes the compact dispatch map. See the
  [BMP note](CBITMAP_BMP_EH_2026_10_19.md).
- **Reimu action root `0x00496540`:** 46,138 callable and 47,008 payload bytes
  match, including all 22 jump tables and remote code. See the
  [Reimu note](REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md#complete-match-801-and-811-share-a-retire-tail)
  and [giant-root playbook](GIANT_ACTION_ROOT_PLAYBOOK.md) for the method.

## Before editing source

Read [AGENTS.md](../AGENTS.md) and the [matching contract](BUILD_MATCHING.md).
Check the shared worktree and pinned inputs:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

Run one bounded VC8/analyzer job at a time. Replay the affected unit and
accepted consumers rather than the whole corpus. Compare the complete owned
code, relocations, dispatch data and applicable EH before giving exact credit.
Preserve both Wine prefixes, analyzer projects and detached worktrees. Commit
verified checkpoints as `gpt-6.2-sol: <summary>`.
