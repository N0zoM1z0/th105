# Wave pointer deque back origin, 2026-11-03

The real wave-service linked CIL graph emits a `std::deque<BgmBufferRuntime *>::back` helper. Its complete 91-byte body matches native `0x4052B0` after replaying the three named calls to the independently pinned static invalid-parameter routine. The complete same-size candidate inventory has one hit; no bytes are masked. This is compiler-generated standard-library code, not an authored exact match.

The exact 224-byte wave loader calls acquisition at `0x405090`; acquisition
calls the helper at `0x405111`. The linked proof checks the actual reachable
calls in the rebuilt graph and all 91 back-helper bytes. Both game
callers now match in the same unit; the back helper remains compiler-owned.
