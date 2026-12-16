# TH105 reconstruction handoff

Work only on the original Japanese TH10.5 v1.06a at `resources/th105.exe`
(SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`).
Follow [AGENTS.md](../AGENTS.md). The [progress page](PROGRESS.md) counts exact
functions, not whole-PE placement, global storage or playable builds.

## Resume here: game linkage

```sh
scripts/repo-python scripts/probe-game-link.py
```

This compiles a WinMain-rooted selection of real providers with VC8 SP1 `/GL`
and tries a Windows executable link. It never uses comparison bindings or
forces unresolved references. It uses x86 MinGW DirectInput data and GUID
archives (`--dx-lib-dir`) and LLVM dlltool for the Direct3D imports
(`--dlltool`). The WinMain-rooted sources and pinned PNG/zlib/Xiph providers
compile, but LINK ends with 36 unresolved references and produces
no game EXE. Use
`build/game-link/application/link.log` as the working list.

Use TH08's native Windows bring-up as the integration model: one real
source owner per object and a gameplay smoke separate from exact comparison.
As in TH20, the linker now gets the original icon, icon group and manifest
from the hash-checked target, as an ignored `.res` file. A VC8 smoke link
reproduced all three resource payloads (`build/game-link/resources/resource-check.log`).

The window callback now uses `ApplicationState` at `0x00702820` rather than
its own undefined view. All six comparisons in
`exact-first-application-window-messages` still match, including the handler's
switch payload (`build/game-link/window-messages-exact.json`).
`src/platform/ApplicationStartupData.cpp` supplies the startup strings, GUIDs
and zero-initialized path/window cells missing from the comparison-only graph.
Its native object matches all 25 constant payloads and four zero-storage
symbols against the original PE (`build/game-link/startup-data-check.log`).

Scene ID 1 now constructs the real `Opening`: one type owns construction,
update, render, teardown and the timeline cluster. The factory's Opening
constructor reference resolves, `CSceneBase` reads the live application fade
pointer, and the startup callback interfaces no longer reference undefined
base implementations. Focused reports are under `build/game-link/scene-owner/`,
including the six Opening vtable slots, the shared constructor/destructor EH
and both complete timeline switch payloads.

The original Japanese installation is available locally. The standalone
VC8-built archive smoke mounted `th105b.dat`, `th105a.dat` and `th105c.dat`
under Wine and read the opening script entry (`opening.cv0`, 10,587 bytes;
`build/game-link/scene-owner/installed-run.log`). The DAT links are staged
privately under `build/game-link/installed-data/`. Use them after the game
links; do not run the shipped executable in place of the rebuilt game or
commit the assets.

`CSelect`, `CSelectSV` and `CSelectCL` now use the same selection layout in
the factory, constructors, destruction and callbacks; the game probe no
longer reports the conflicting RTTI definition. The SV/CL virtual updates
and entry call the real input and base methods. Focused comparisons,
including the shared menu-clear exit, are in `build/game-link/select-owner/`.

DirectInput init, keyboard, mouse, gamepad enumeration and shutdown now
use the actual `g_direct_input_backend`. The SDK descriptors match all
311 target object records including their GUIDs. A standalone VC8 smoke
created a real Wine window, initialized keyboard and mouse, enumerated
gamepads, and verified the same object was cleared at shutdown
(`build/game-link/directinput/smoke-run.log`).

The game now links the real audio scheduler and shares the application thread
and critical-section providers. Its standalone LTCG smoke started via CRT
initialization, signaled a listener, removed it and exited cleanly
(`build/game-link/audio-scheduler/smoke-run.log`).

`DirectSoundDevice.cpp` owns the device, primary buffer and listener used
by startup and shutdown, without pulling in the unfinished Ogg source view.
The standalone Wine smoke created a primary buffer and played PCM from a
secondary buffer before clearing the owner (`build/game-link/directsound/smoke-run.log`).

VC8 accepted a GNU `dsound` import archive but emitted an empty import table
for that DLL. The DirectSound smoke worked after switching to short COFF.
The probe now generates short COFF libraries for `d3d9.dll` and `d3dx9_33.dll`.
A separate VC8 smoke matched all five target imports by name and called them
under Wine (`build/game-link/dx-imports/`).

The renderer now owns `g_render_mode_manager` and links the native lost/reset,
primitive, sampler and present paths. The VC8 COFF object reproduces all 52
initialized bytes after vptr relocation and both virtual slot targets. Its
initial depth comparison is `D3DCMP_LESSEQUAL` (`build/game-link/render-mode/`).

The angle table must be filled before WinMain, not left at its on-disk zero
state. The target CRT slot `0x006C0368` jumps through `0x006BE770` to `0x004065B0`,
which fills 3600 cosine entries, pins the four quadrants and seeds MT19937
with zero. The game now links the natural initializer. A standalone VC8/Wine
run verified all 3600 reconstructed values and the first seed-zero random
value (`build/game-link/angle-startup/`).

The title and selection asset paths and selection grids are now defined in
`src/ui/MenuSceneData.cpp`. Select entry and update share the original 16-entry
character grid. All 21 source-owned data symbols match the full target
payloads (`build/game-link/menu-data/data-check.log`).

The title scene now brings its real update, render, enter, exit and destructor
into the game link, and uses the same angle lookup and menu cursor as the
rest of the game. All six vtable slots, the update's two jump tables and six
allocation unwind paths were checked against the target
(`build/game-link/title-owner/`). This exposes the title submenu constructors
and input, audio and UI resource providers in the link log.

`g_title_resource_manager` now owns the concrete texture manager at
`0x00702798` and its eight binding-cache cells. Bind and release use the
existing D3D backend device. A Wine smoke bound and unbound a real D3D9
texture, rejected the released token and reused its slot with a new generation
(`build/game-link/texture-owner/smoke-run.log`).

The production link now includes the archive-backed texture loader. Under
Wine, a standalone VC8 build mounted the three installed DATs and uploaded,
bound and released all three textures referenced by `title.dat` plus
`menu_item.bmp` (`build/game-link/texture-loader/smoke-run.log`). The archives
lack the separate `base.cv2` entry; the loader correctly returns a zero
handle for it. The title render path draws the design and menu instead.

The bitmap loader now reads the live palette pointer at `0x006FA25C`, part
of the eight-byte object at `0x006FA258`; its CRT cleanup matches the target
at `0x006BEE40`. Select's constructor and portrait binding now call the
real texture loader directly. The full Select constructor still matches its
callable body, remote unwind code and unwind metadata
(`build/game-link/select-texture/ctor-eh.json`). The design loader and its
sprite, tile, gauge and number renderers now link to the same texture manager
and D3D device. A standalone Wine test loaded `title.dat` from the installed
archives and drew its 15 objects; readback found 305,810 pixels different
from the first pixel (`build/game-link/design-owner/smoke-run.log`). This was
a design frame, not a launch of the full title scene.

The game link now includes the real script factories, parser and pending
command queue. A Wine smoke linked the production objects, registered the
actual Opening command set and loaded the installed Opening script twice.
Each pass produced 270 commands, 70 picture records, one BGM cue and a terminal
beat of 126 (`build/game-link/script-runtime/smoke-run.log`).

The Opening timeline now links its native sprite setup, transforms and
submission functions. A Wine smoke linked the production objects and loaded
all 70 picture textures into 29 drawables, produced 193 timeline events,
and released all 70 handles on cleanup (`build/game-link/opening-assets/`).
It did not run the Opening clock or play the BGM cue.

Scene startup and frame update now share the real keyboard, gamepad vector,
key-state table and combined menu input. VC8 matched the complete bootstrap
and its unwind sections. In Wine, X11 Down and Z events passed through
DirectInput into the production hold counters and moved a real menu cursor
one row (`build/game-link/menu-input/key-run.log`).

The async scene launcher and shutdown now share the real eight-byte thread
owner (`0x006FBDC8`). Fade setters, update and overlay share the same three
live fade cells. All 14 affected comparisons matched, including the async
worker's 22-byte aligned dispatch payload and the launcher's 79-byte unwind
envelope checked separately (`build/game-link/scene-transition/`). The Wine
smoke exercised both fade setters and the shared thread handle; the five
actual worker cases still need their dependencies.

Select, story setup and the battle loader now use the same 0x50-byte
`MatchSetup` at `0x006FCA48`, with real card deques in both sides. The CRT
slot at `0x006C02E8`, both side callbacks and the startup/cleanup code replay
exactly, as does the full match-mode dispatch table. In Wine, a CRT-started
smoke wrote independent cards into both sides and checked the initial
scene modes 22 and -1. All 55 affected comparisons and Select constructor
EH passed (`build/game-link/match-setup/`).

Select now binds the actual live keyboard or gamepad input records. The
selector and title mode setup call the native checked VC8 vector subscript
at `0x0043B300`. All 22 affected comparisons passed. A Wine smoke covered
keyboard fallback, separate source selection, duplicate rejection and
reassignment (`build/game-link/input-selection/smoke-run.log`).

Scene ID 0 now constructs the real `CLogo` on the native global `IScene`
interface. The six virtual slots, RTTI, and all 240 bytes of constructor and
destructor EH agree with the target. In Wine, the standalone logo scene
loaded `data/scene/logo/0000.bmp` from the original DATs, rendered a frame
with 304,311 non-uniform pixels, and waited for the async request to clear
before returning scene 1. It released the texture at teardown. All 75 focused
comparisons passed (`build/game-link/logo/`).

Startup volume and fullscreen choices, Select's default mode and shutdown
serialization now share the CRT-owned `GameConfig` at `0x006FC598`. Shutdown
reads the live D3D windowed flag. The original config constructor, load and
save bodies and their EH replay exactly. A Wine smoke verified defaults
without a config, then a write/read round-trip in a private staging directory
(`build/game-link/game-config/`). Profile loading also needs the file and
text-texture providers before it can join the executable link.

The game link now includes the native BGM stream and pinned Xiph decoder.
A separate VC8/Wine executable mounted the installed DATs, decoded
`data/bgm/op.ogg` to stereo 44.1 kHz PCM, read back 16,357 nonzero samples
from the DirectSound buffer, and observed its play cursor advance.
All 23 affected comparisons and eight audio data payloads matched
(`build/game-link/bgm-stream/`).

Scene startup, config gain and shutdown now use the same BGM service at
`0x007026E0` as the two COM worker threads. The Wine service smoke played
an archive track after its scheduled delay, faded and retired it, reused the
slot with a new token, and exercised the immediate-play path and thread
teardown (`build/game-link/bgm-service/smoke-run.log`). Factoring the
DirectSound status, play and volume operations through the embedded buffer
preserved the native pointer checks in all five scheduling/fade comparisons
(`build/game-link/bgm-service/gpt-web-bgm-service-runtime.final.json`).

Opening now calls the live BGM service, writes the played track to the real
score music set and uses the native sine/cosine lookups for easing. A standalone
Wine build of the production timeline ran all 54.128 seconds against the
original DATs, drew 107 frames, observed the BGM play cursor advance and
released all 70 textures (`build/game-link/opening-bgm/smoke-run.log`). This
does not launch the full game. The score constructor/destructor, CRT entries
and unwind regions, and the full Opening update switch payload match the
target (`build/game-link/opening-bgm/owned-extents.log`).

The scene factory now uses the shared 0xBC-byte `CLoading` for the local
loading screen and its SV/CL variants. The base loads `0002.bmp`, starts async
request 3 and renders the pulsing sprite; the network variants only remap
the base update result. The focused comparisons, all three vtables and
RTTI graphs, and 240 bytes of constructor/destructor EH matched
(`build/game-link/loading-scene/`). The loading worker's battle setup still
needs its providers before this screen can complete a real transition.

Input lookup, profile menu data, scene shutdown and match setup now use the
same two `PlayerSlotRecord` objects at `0x006FBF20`. Each owns its input
manager and 20 card deques. The CRT slot at `0x006C0318` and both array
callbacks replay exactly, as do the destructor, 296 bytes of lifetime EH,
and the match-mode switch with all eight destinations. A Wine smoke
verified independent deck copies, keyboard binding and rejection of a
missing gamepad on the real CRT-started slots (`build/game-link/player-slots/`).
It did not load the profile files.

The game now links the real character-name and policy maps and the default
deck loader. Bootstrap and the character-name lookup share the map at
`0x006FCF70`; the deck loader owns the same 0x30-byte CSV context as the DAT
parser. The deck loader's six-state EH and the parser's switch and cleanup
match. In Wine, the production loader decoded the 15 character deck CSVs
from the installed DATs and initialized 300 cards in each CRT-started slot.
The smoke populated the native name map before running the loader; it did
not run all of startup (`build/game-link/default-decks/`).

Game configuration now initializes both player slots through the native
profile reader, writer and GDI text-texture path. In a clean private Wine
staging directory, startup wrote two 726-byte default profiles and the
Direct3D textures contained 558 nontransparent texels each. A second startup
loaded the configured custom profile and restored its edited card. The old
name textures were retired and the new ones released at cleanup
(`build/game-link/profile-startup/`). These tests ran the profile startup
routine, not the whole application.

The window callback, profile editor and shutdown now share the CRT-started
IME owner at `0x00702B80`; the control thread has its real 20-byte mouse
state at `0x00702B6C`. The window and profile-menu switch payloads match. In
Wine, the rebuilt window procedure received text, handled backspace and
accept, and obtained an IME context; DirectInput filled the mouse state
(`build/game-link/input-owners/`).

The scene manager now initializes and releases the real wave service at
`0x00702288`. Its ordinary and spatial buffers share the native `CDSBuffer`
and `CDS3DBuffer` classes with the BGM path. The wave-service CRT lifecycle,
run-time buffer initialization, and both buffer RTTI graphs match. In Wine,
the production owner created 32 ordinary and 32 spatial DirectSound buffers,
verified silence, applied master gain, and released all buffers and spatial
interfaces (`build/game-link/wave-pool/`).

Select now uses the native guide renderer, original RNG policy and live
player-slot, character-name and score accessors. The constructor still
matches all 4,247 main bytes and its 649-byte EH envelope. A Wine smoke read
`data/guide/90.bmp` through the original DAT loader, drew 3,791 nonuniform
pixels, and exercised the strip's scroll, fade and texture teardown
(`build/game-link/guide-overlay/`). It did not launch Select through the game.

Indexed effects now share the wave service's typed `CDSBuffer *` pool and
128-entry table at `0x006FCA98`. In Wine, event 39 decoded from the original
DATs into a 4,408-byte DirectSound buffer, played and restarted, reflected
the config gain, rejected the released token and reused the slot with a new
generation (`build/game-link/wave-events/smoke-run.log`). The focused units
match in their comparison contexts. The linked `0x004184B0` leaf uses a
four-byte larger stack frame in the service comparison DLL than in the
original; the standalone callable comparison remains exact. The full
preload still needs `initialize_shared_battle_runtime` at `0x00438F50`.

Scene startup and shutdown now load and persist the same `ScoreData` at
`0x006FCC98` that Select and Opening read. The alignment warning is gone.
Score load, save, defaults, story refresh and scene bootstrap/shutdown
match in their units; the loader's vector catches and the default profile's
implicit cleanup also replay (`build/game-link/score-storage/owned-extents.log`).
In private Wine staging the real story-event routine skipped publication
in setup mode 2, then wrote a 65-byte `score.dat` in local mode. The 252-byte
decoded payload matched the expected masks, counts and 24-byte record. This
exercised save and codec.

Common and per-character spell cards now use the native checked map/deque
and the live text-font owner. Target CRT slots `0x006C02D0..0x006C02D8`
identify the handle deque, record map and font at `0x006FA6C8`, `0x006FA874`
and `0x006FA6E0`. The 1,646-byte card parser, its unwind data, and the
startup/cleanup callers compare exactly. The original-DAT Wine smoke loaded
six common cards, uploaded seven card/text textures plus the card bar, and
read 3,252 nontransparent text texels. With the name map populated, it ran
the no-file score defaults, saved and reloaded all 1,128 story records, and
verified release of all eight common texture tokens
(`build/game-link/common-cards/smoke-run.log`).

Title and Select now share the real checked `std::list<Menu *>` at
`0x006FD288`; `0x006FD290` is its size field, not a second counter. The
menu-stack entry points, both Title switch tables, and affected unwind
regions replay exactly (`build/game-link/menu-stack/owned-extents.log`). In
Wine, the stack smoke dispatched the update/reset virtuals, honored both a
held button and a fresh key press, and deleted menus in stack order.

Scene startup, frame rendering and shutdown now use the native profile UI
resources, including the `CProfileList` at `0x006FD2C8`. The vtable,
resource literals, CRT owners and affected EH regions were checked
(`build/game-link/profile-ui/owned-extents.log`). In Wine, the profile UI
smoke loaded ten design objects from the original DATs, created and listed
two default profiles in private staging, drew 306,803 nonuniform pixels,
and released all 13 textures. It did not launch the profile editor through
Title; its older list/string call sites still need the same providers.

Scene startup and shutdown now use the real battle effect at `0x006FD394`.
The build embeds the original 2,760-byte D3DX effect as read-only data in
an ignored generated source file. The effect owner's two reset slots and
CRT registration were checked in the linked image. In Wine, the original
`SampleTexhnique` completed four effect passes, accepted both reset callbacks,
and released and reloaded cleanly (`build/game-link/battle-effect/`). No
battle scene was involved in this smoke.

Select's match-mode dispatcher now links against the live session pointer.
All 556 bytes at `0x0043AC60` match, including its eight relocated switch
entries and alignment. In Wine, the local branch copied the edited deck,
loaded the opponent's original DAT deck, linked the keyboard owner, and
selected the alternate palette when both characters matched. The practice
branch chose category 3. The smoke fixed the RNG seed after DAT index
loading, which also uses the game's MT state
(`build/game-link/match-runtime/smoke-run.log`).

Title now reads the replay-mode byte at `0x006FBDD0 + 0xEC` from the
CRT-owned replay storage. Its two embedded `CInputManagerEx` instances use
the live input implementation. The accessor, replay owner, Title switches,
CRT callback, and both replay EH regions replay exactly. Wine dispatched
independent injected inputs through the live virtuals and exited with a
populated replay slot (`build/game-link/replay-owner/`). Replay menu/file
loading is not wired yet.

Select now dispatches palette loads through the same one-byte archive mode
used by startup, the bitmap uploader and the text/audio readers. The loader
at `0x00408F70` writes to the live palette owner at `0x006FA258`. Select's
4,247-byte constructor and all its unwind records still match. Wine matched
all 15 character palette payloads to the original DATs and checked the loose
BMP conversion (`build/game-link/select-palette/`).

The PAT decoders for effects (`0x00437EC0`) and fighters (`0x00461B70`) now
build with the application and share the package reader. The fighter uses
the live palette decoder; effect managers now own the actual pattern deque
and key-to-pattern map at `+0x74` and `+0x88`. Both decoders, their EH regions,
all four effect-manager lifetime families and the deque cleanup at `0x00420AF0`
replay exactly. A Wine decoder fixture loaded Reimu's stand (10 textures and
10 frames) and the shared battle effect (304 textures, 90 blocks and 453
frames) from the installed DATs and released all uploaded textures
(`build/game-link/effect-pat/`). Reimu's unused slot 0 names the separately
loaded palette and has no texture. The decoder fixture does not run effect
actors; Select still needs the object-pool and animation virtuals.

Title's mode dispatcher at `0x0043B8F0` now links and uses the shared
input, profile, and replay owners. The complete 286-byte routine still
matches, including the call that launches async request 2. The network
branch's input-binding member and 623-byte nameplate renderer also match,
including the renderer's cleanup. In Wine, a result fixture bound both
input endpoints, shared the local profile and replay pointers, rendered
434 and 496 visible texels in its two nameplate rows, then released the
texture (`build/game-link/title-match-prep/`). It did not open a connection
or start the game scene worker.

Title's Config branch now constructs one native `CMenuConfig`. It uses the
live GameConfig, profile strings, D3D windowed state, and audio gain setters.
Both switch extents and the constructor/destructor unwind regions match;
the linked vtable has all four native slots. In Wine, the menu stack drove
both gain settings from 100 to 95, toggled Continue, drew 19,497 nonuniform
pixels and saved both profile names. Releasing Cancel popped the menu and
freed its meter and guide textures (`build/game-link/config-menu/`). This
fixture opened Config directly through the menu stack, not through a game
launch.

Title and scene shutdown now share the native session cleanup at
`0x0043B0A0` and socket shutdown at `0x00412FD0`. The process-wide Winsock
critical section is the `+4` member of the CRT-owned object at `0x006FA260`.
Both linked CRT callbacks and the complete startup dispatch match. Wine
verified the two disconnect datagrams on loopback, removal of the peer,
joining the event worker, socket closure and reference counts `2 → 1 → 0`
(`build/game-link/network-shutdown/`). Network menu connection setup is
still separate from this shutdown proof.

The common profile-menu helpers now use the live `CProfileList` and native
strings rather than byte-layout string/list views. Profile, player assignment,
and Connect callers retain their exact switch and unwind regions. A Wine
fixture selected `Profile2P.dat`, obtained the trimmed display name, accepted
and dismissed a prompt through the live input state, and rendered 82,088
nonuniform pixels (`build/game-link/profile-menu-support/`). The full profile
editor still needs its remaining submenu and file-operation providers.

Title now constructs the native `CMenuMusic`, backed by `CDesignBase`,
`CsvContext`, and live score unlocks. The Wine list fixture read all 31 tracks
from the original DATs, unlocked `data/bgm/op.ogg`, rendered both columns,
and released the text textures (`build/game-link/music-room/`). The constructor,
update, render, list population, and Title dispatch remain exact; the fixture
does not open Music Room through Title. Its Profile submenu still needs the
native `CProfileMenu` constructor.

Next, connect the Select actors, shared battle runtime, scene factories
and async battle setup. The complete Wine smoke must reach the title menu,
respond to input, and enter a local match.

## Paused: last function match

[`open_package_file_entry` (`0x0041BFA0`)](PACKAGE_FILE_ENTRY_2026_10_19.md)
is still non-exact. The current strict replay reproduced the two differences
at `0x0041C04C` and `0x0041C04E` across 356 bytes; its four selected peers
remain exact (`build/gpt-6.2-sol-package-opener/frontier-lifetime/baseline.json`).
RTM and a separate real CRC provider did not improve the retry allocation.
See the opener note for where to resume if per-function matching is reopened.
