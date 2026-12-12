# Exact allocator in the checked endpoint receive link

`std::allocator<NetworkReceiveAddress16>::allocate @ 0x00413CC0` matches all
**81 bytes**, followed by **15 `INT3` alignment bytes**. The exact checked
`_Insert_n` calls it from `0x004166CA` with the runtime count in ECX. The
body compares the 16-byte element size against the maximum count before
calling `operator new`.

```sh
timeout 95s nice -n 19 scripts/repo-python scripts/linked_endpoint_allocator_origins.py
```

The replay uses `exact-first-network-rejection`, the same real receive link
that matches the [endpoint-list handler and vector growth](NETWORK_UDP_RECEIVE_HELPERS_2026_10_30.md#endpoint-vector-growth-and-range-erase).
The old all-CIL import build's source closure no longer describes the
current receive graph. The configured link binds its own source, objects,
compiler and image through standard build provenance; the origin anchor
only binds the native allocator body.

Three relative calls resolve to `operator new`, `std::exception` construction
and the noncontinuable CRT throw. The two absolute fields refer to the
actual `bad_alloc` vtable and ThrowInfo. The verifier also checks the two
catchable type records, their type names and copy entries, and the complete
11-byte destructor and 25-byte copy constructor. The native allocator hash
is `6d08e87ac96f69df979580b5d6383bfb4812b3bd4bc6be9a373f9e844a0c684d`;
its full canonical body has one inventory hit. All five previously exact
receive entries are replayed in the same image.
