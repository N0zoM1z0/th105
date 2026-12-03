# BGM loading worker and token release

## Loading worker

`run_bgm_loading_worker @ 0x00403CE0` matches 461/461 in the real
stream and handle-manager CIL context. The second-thread wrapper calls
it at `0x00403B7C` after initializing COM. The worker waits on the loading
event, drains pending tokens, starts valid streams, and appends to active
under the service lock or to retired without the lock. It then releases
and removes the retired tokens before reading the running flag again.

Using named references to the three real `std::list<BgmHandleResult>`
queues restores the original VC8 scheduling for checked access, node
insertion and removal. The value used for insertion is read again after
stream start, not cached from lookup. The direct-member spelling also
emits 461 bytes but changes the list registers and loop alignment. The
actual stream provider supplies the private EAX start entry; lookup stays
ordinary ECX and release uses EAX in this link. These calls do not promote
any supporting body in this unit.

The earlier standalone comparison stopped at the base-only global
binding. The linked unit uses the existing typed service-object anchor
for the observed field offsets. It replays all 15 direct calls and 30
data references.

```bash
scripts/repo-python scripts/build.py --unit exact-first-bgm-loading-worker --compare --json
```

The full comparison and source controls are in `build/bgm-loading-work/`.
The stream start itself is still nonexact.

## Exact release through shutdown

`BgmAllocationManager50::release @ 0x00404270` is exact 184/184 in
`exact-first-bgm-service-lifetime`. Exact shutdown (449 bytes) reaches
the private EAX entry at `0x00403571`, `0x004035B9` and `0x0040360D`.
Separately emitting the checked pointer accessor preserves the native
call. Copying the actual packed token into an aligned local recovers the
original register schedule and `0x0c` stack allocation. Aligning the free
list index instead reaches the right length but leaves an eight-byte frame
gap.

The stream destructor's independent witness uses the exact owning
manager destructor call at `0x00403FD3`; the cleanup still reaches the
exact reader owner. See [allocation](BGM_ALLOCATION_CONTRACT_2026_10_29.md)
for the other side of the handle lifetime.
