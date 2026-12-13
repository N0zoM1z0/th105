# D3D reset-listener removal at `0x00414D50`

`exact-first-d3d-listener-removal-linked` now reproduces the native checked
list erase's stack ABI without a replacement method. The real
`AngleLookup.cpp` CIL input excludes EBX from incoming argument transport,
so the erase receiver is pushed along with the result pointer and checked
iterator. The complete SDK erase at `0x00414DE0` matches 96 bytes and all
three call relocations in this link. It is the same native entry reached by
audio listener removal at `0x004194A6`.

The removal function still differs at 37 byte positions in its 140-byte
body. The first is `0x00414D5A`. The target takes the listener into EBX
before `EnterCriticalSection`; VC8 loads it into EAX just before the search
loop. The original erase and unlock path already match. Shifting the
ordinary pointer copy before the lock, wrapping it in a record, or using
the real typed backend instead of its view does not change the load.
A volatile parameter snapshot hoists the load and reduces the mismatch
to 14 positions, but puts the listener in EDI instead of EBX. The C2 frame
trace also shows why its frame grows from `0x0c` to `0x14`: the checked
iterator used by `find` and the hidden return from `erase` share one
eight-byte stack slot in the selected build, but get separate slots in
the hoisted trial. Assigning the erase result back to `found`, explicitly
reusing the begin iterator, and borrowing the returned iterator do not
recover that overlap. Keep the nonvolatile baseline. See
`build/goal-21/listener/{selected-stack,volatile-argument-first-stack,erase-result}.log`.

A scoped lock that owns the typed key still sinks the load past entry.
Wrapping the entire operation in an inline function instead outlines the
SDK search and tail-jumps to `LeaveCriticalSection`. Preserve the inline
search and normal return while recovering the listener lifetime. See
`build/goal-21/listener/{key-lifetime,ownership,find-owners}.log`.

The native CFG locks the backend critical section at `0x007036A4`, searches
the list at `0x0070384C`, conditionally erases the checked result, then always
unlocks. The target compare includes the internal NOP and excludes the four
INT3 bytes following `RET 4`. The game's shutdown at `0x00418040` calls the
removal at `0x00418044` before releasing the effect. Keep that observed stack
argument: previously joining it through a private backend member changed the
caller to pass the listener in EAX.

```sh
scripts/repo-python scripts/build.py --unit exact-first-d3d-listener-removal-linked --compare --json
```

The selected comparison still reports `mismatch`. See
`build/goal-21/listener/{formal.json,snapshot.log,erase.json}`.
