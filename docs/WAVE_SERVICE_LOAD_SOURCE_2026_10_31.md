# Wave-service handle load

`WaveService::load_wave @ 0x00401AF0` matches all 224 bytes, including both
`RET 8` exits. The VC8 linked unit uses the existing reader, DirectSound
and checked handle-manager code. The comparison replays five direct calls
and both absolute references, including the typed `CDSBuffer` RTTI/vtable
binding.

The service acquires a stable pointer cell and packed token, creates the
12-byte buffer, publishes it and loads the requested path. On failure it
deletes the buffer if present, recycles the token and returns zero. On
success it rounds the product of gains `+0x454` and `+0x450` before
applying the threshold/log conversion and updating the DirectSound buffer
if its resource exists. It returns the token through the value-result
parameter.

An aligned copy of the real `+0x454` input recovers the frame, gain slot
and 224-byte length. This alone still puts the acquisition receiver in
ECX, not EDI. Emitting checked `std::vector<BgmBufferRuntime **>::at` in
a separate SDK CIL input with `/Ob0` keeps that call in the allocator.
VC8 then chooses EDI for acquisition without a private ABI declaration.
Splitting the allocator itself with `/Ob1` does not do so. The out-of-line
accessor alone is sufficient; separate ordinary list and vector providers
are not needed for the loader.

```bash
scripts/repo-python scripts/build.py --unit exact-first-wave-service-load --compare --json
```

The fighter and event wave-loading units replay. The linked pointer-deque
`back` still matches at `0x004052B0` (91 bytes). Acquisition at
`0x00405090` is still 371 versus 364. Keeping its checked-list erase out
of line as well gets the length to 364 but still has an eight-byte-larger
stack allocation and differences after erase. Full diffs and checks are
under `build/wave-gain-alignment-work/`.
