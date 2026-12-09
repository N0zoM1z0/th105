# Profile IME candidate-window initialization

## Exact in the bootstrap LTCG link (2026-12-09)

The function matches 111/111 in `exact-first-application-bootstrap-linked`,
which links it with its bootstrap caller and binds the remaining callees and
thread procedures through `link_code_targets`. See
[the bootstrap note](APPLICATION_BOOTSTRAP_2026_10_16.md). The analysis below
explains why that caller is required.

## The extra four bytes come from the aligned caller (2026-12-08)

The `sub esp,0x34` frame is LTCG keeping a caller's eight-byte alignment, not
a different local layout. The only caller, `ApplicationState::initialize`
(`0x00407DA0`), realigns with `and esp,-8`. In a scratch LTCG DLL, the
selected body compiled under a caller with an aligned frame (an
eight-byte local) reserves `0x34`, with every other instruction unchanged.
This holds whether the callee is static or exported. Under a caller without
an aligned frame it reserves `0x30`, as the current COFF unit does.

So this function becomes exact only in a linked unit whose CIL inputs include
`src/platform/ApplicationBootstrap.cpp`. That caller currently leaves 42
symbols unresolved. Its data globals, strings, GUIDs and `__imp__` slots all
have relocation keys. These do not:

- the direct callees (render state, the input controllers, keyboard, mouse,
  DirectInput, `mt19937_seed_u32`, `BattleThreadHandle::wait_for_exit`);
- the IMM32 and `Direct3DCreate9` jump thunks, which need import contracts
  like the D3DX ones in `scripts/linked_named_imports.py`;
- the three thread procedures whose addresses are taken, which the data
  binder refuses because they live in code.

A trial linked unit (IME exported, bootstrap as CIL, all 33 data bindings)
leaves 13 symbols: the seven callees, three thunks and three thread
procedures. The callees are cheap to add, but `bootstrap_control_thread` and
`bootstrap_graphics_thread` call the application control and graphics
workers, so their closure is most of the game. The bootstrap declarations are
also misnamed: `0x0040D620` is `initialize_gamepad_devices`, `0x0040D810` is
`initialize_mouse_device` and `0x00401430` is `initialize_render_mode_manager`.
This unit needs a target-attested way to bind a taken code address before it
is practical.

The same rule probably affects the other non-exact callees of the bootstrap
root (`initialize_graphics`, `initialize_audio`) if they have aligned locals.

`initialize_ime_window_state` at `0x0040E780` is reached from application
bootstrap at `0x00407ED1` when the IME option is enabled. It obtains the window's
IME context, stores it in the profile controller and sets the candidate form's
exclusion rectangle to the current window dimensions. The source uses the
existing controller and bootstrap window, ordinary Windows-compatible layout,
and the native direct IMM32 thunk boundaries.

The complete native and source bodies are each 111 bytes, but the first mismatch
is the stack frame size at +2 (`0x34` versus `0x30`). The relocated candidate
SHA-256 is `f4e320163f2f4f9ac534337564f8008d1755e992f951e76e9082e6c9a6acc504`.
Only the prologue and epilogue frame-size bytes differ. A resolved CIL
build using the VC8 SDK's real `Imm32.lib` still reserves `0x30`. HWND and
context references leave that frame unchanged. Pairing the form with the
actual context as a local request reserves `0x34`, but adds a context store
at `+102` that the target does not execute. Neither trial is selected. See
`build/profile-ime-work/`.

The bounded observer compares five successful mocked rectangle/context cases
across native instructions, source instructions and an independent model,
including negative coordinates, empty dimensions and a null context. A modified
candidate style is a negative control. The unused position words are not
asserted, matching the observed writes. Actual Win32/IME behavior, provider
failure and full-game execution were not tested.
