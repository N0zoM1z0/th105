# Text texture wrapper and population backend

`TitleResourceManager::create_text_texture @ 0x00404D00` matches all
111 bytes, and its private population backend at `0x004097A0` matches
270/270. The linked unit compiles the actual font providers and checked
handle manager together. It verifies the backend through the exact
wrapper's unexported call at `0x00404D3A`.

## Source shape

The wrapper zeroes the acquired stable cell before population. On negative
HRESULT it recycles the token and returns a zero handle; otherwise it
returns the token. Keeping separate value-result construction on these two
paths prevents an early write to the hidden result and removes an extra
callee-saved register. Using the checked slot accessor and list erase as
separate SDK CIL inputs, as in [the wave allocator](HANDLE_MANAGER_ACQUIRE_SOURCE_2026_11_04.md),
restores the native acquisition call's register and scheduling.

An 8-byte-aligned copy of the actual height input gives the backend EAX
height, ESI font, five stack arguments (`cell`, `text`, `width`, and the
two output pointers) and `RET 20`. The copy participates in the square-cap
clamp and clear size; it does not create an extra store. Without it, LTCG
passes width in ECX and returns with `RET 16`. Aligning `LockRect`'s real
local result instead closes the wrapper but reverses the clear-size
multiply's register order in the backend. Aligning width changes the
clamp and argument schedule. Splitting the backend alone did not remove
width promotion.

The target tests caps+`0x64` bit `0x20` before either lock and enlarges the
smaller unsigned dimension if required. The first lock brackets
`D3DXCreateTexture`; negative creation status exits. The second lock
brackets `LockRect`, the clear/render path for status exactly zero, and
`UnlockRect`. The source preserves the cursor/base/pitch/width/height font
stores, signed pitch division and the texture reload after rendering.
The backend passes the real optional output pointers to `0x00412670` and
returns the saved lock status.

## Replay

```bash
scripts/repo-python scripts/build.py --unit gpt-web-text-texture-runtime --compare --json
```

The comparison replays all three calls in each body, including the named
`d3dx9_33.dll!D3DXCreateTexture` thunk, and all ten backend data references.
The profile-result and network-result callers replayed. Diagnostics and
formal results are under `build/text-texture-match/`. The independent
font renderer at `0x00412670` remains nonexact.
