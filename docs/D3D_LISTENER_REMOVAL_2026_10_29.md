# Global D3D reset-listener removal 414D50

Newly source-selected and authored, not exact. Complete 140/native140 compares
with first mismatch+10; selected compiled SHA-256
514d35f5c04428774120162de04f76ab94b95bcd8980140b9a78a1ff032dd373.
Canonical native SHA-256
70b69513f402cfbe3ff69959a6b972429b7e2abcb257ff63a3c1aab85fe30d18.

Exact effect shutdown 418040 calls it at 418044 before releasing the COM effect.
The native 49-instruction CFG locks the global backend critical section 7036A4,
searches reset-listener list 70384C/head703850, compares the checked result to
end, conditionally calls erase 414DE0 and always unlocks. All 140 bytes, including
one internal NOP, are compared; four subsequent INT3 bytes are outside the body.
The global listener ownership operation is application code, independently of
the compiler-library origin of its list helpers.

Source preserves the existing ordinary stdcall facade and actual effect-pointer
parameter, converting it to the reset-listener pointer view. It uses standard
find with a named result, conditional erase and the real critical-section
implementation. Only the complete removal entry is exported/selected in
exact-first-d3d-listener-removal-linked. The original nominal declaration/TU
and private erase calling convention remain unknown; no fake ABI is asserted.

An isolated data binding verifies backend+0/+4/+1AC/+1B0 as loader-zero DWORDs.
The preexisting aggregate binding and consumers are unchanged. The source
and target consume the same actual list/lock fields; comparison masks nothing.

The target loads the pointer argument into EBX before entering the critical
section; this source loads it later. Target erase passes its private receiver
on the stack, whereas pure CIL chooses EBX. A genuine ordinary COFF explicit
std::list<DeviceResetListener*> provider changes that call to normal ECX but
still yields 140/140 first+10. Direct listener-pointer parameter and effect-pointer
facade produce the same pure-CIL bytes. Those diagnostic alternatives are not selected. Putting the actual SDK erase in a separate
`/Ob0` or `/Ob1` CIL input and naming the listener before the lock also
leaves the body 140/140 with first mismatch `+10`.
See `build/d3d-listener-work/` for those complete diffs.

Audio listener removal also calls the same native erase body, at `0x004194A6`.
A diagnostic link of both real callers with a shared `std::list<void *>` erase
still passes the receiver in EBX rather than on the stack. The D3D body remains
140 bytes and first differs at `+10`; audio listener creation stays exact.
The shared pointer view is not selected. See `shared-ob0-414d50-diff.txt` and
`shared-ob0-419400-diff.txt` in the same build directory.

The audio caller now matches independently through an ordinary COFF
listener-list member with the native stack ABI. Applying the same boundary
in a D3D diagnostic restores the erase path and leaves 37 unequal bytes in
140. All remaining differences are before or at the pointer comparison at
`0x00414D84`. The compiler leaves the argument read after the lock and
compares via EAX; the target carries it across the lock in EBX. A typed
predicate, `bind2nd`, and separately initialized checked endpoints did not
move that load. Keep the existing source and focus on the argument's
lifetime across the lock. See `build/d3d-listener-work/sol-d3d-stack-erase.txt`.

Linking the actual effect shutdown against a private `D3DBackend` member does
not restore that lifetime. Both `__thiscall` and `__stdcall` member declarations
specialize to a receiver-free entry taking the effect in EAX. The shutdown call
then moves the effect to EAX instead of pushing it at `0x00418043`; the removal
body shrinks to 138 bytes and still first differs at `0x00414D5A`. Keep the
stack-argument facade. See `build/d3d-listener-work/sol-d3d-erase-owner-edge.txt`.
