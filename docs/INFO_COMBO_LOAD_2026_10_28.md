# Combo resource load 0x0046A8C0

The complete 413-byte loader now matches. Compile it through
`src/battle/info/InfoComboResourceLoadContext.cpp` so VC8 sees the actual
`CDesignBase::bind_object_alt` definition. The call remains outlined at all
ten sites. With the binder visible, VC8 no longer saves EBP for a separate
adapter-slot address: EDI holds the found object, and the old adapter load
and new adapter store both use `[EDI+0x3C]`. The loader source and the shared
classes are unchanged.

Canonical SHA-256:
`396333d39a6ed32d902c670f80a884eacb5eb714a347451d93576e0201c61f48`.
`build/info-combo-work/sol266-loader-formal.json` contains the strict body
comparison. The binder remains exact over all 118 bytes in that object;
both InfoManager callers (`0x0046E960`, `0x0046EB90`) and their accepted
unit peers replay exact. The receipts are in the same directory.

## Recovery history

The standalone candidate was 427 bytes, first differing at `+2` because it
saved EBP.

The native root virtually loads data/battle/combo.dat, looks up ids 1000..1003,
releases each old number adapter, allocates an 8-byte typed adapter and enables
the corresponding object. Bindings are int 5C, float 64, int 68, int 60 in that
order. It then looks up ids 2103/2104/2105/2100/2101/2102 into the six slots 44..58.
All allocation-null paths and scalar delete/new order are preserved.

The public candidate uses the shared CDesignBase and CNumber types, an
observed UI-header18/embedded-number view, and owner fields from the exact
combo renderer. The full native extent ends at 46AA5D exclusive. Nominal
original owner names and return-value semantics remain unresolved; the local
candidate does not manufacture a return value or change existing caller ABIs.

The static-type evidence that closed story binding was independently tested
here rather than assumed transferable. An outer-UI adapter-field view, direct
post-release allocation, and a typed lookup output did not remove the
extra adapter-slot address lifetime in the standalone candidate. Those
controls kept the shared CNumber implementation intact.

The added path literal is independently pinned to 6C35E0 including NUL. Only the new
unit was compiled; no shared header, existing binding or caller source changed.

## Shared owner follow-up, 2026-11-09

Loading and rendering now share the observed 0x6C combo layout, with a real
CDesignBase prefix and actual CDesignNumber values. The ten lookups call the
existing bind_object_alt implementation at 420B90 rather than aliasing the
separate find_object method. The complete 427-byte candidate is unchanged.
See `INFO_COMBO_SHARED_OWNER_2026_11_09.md` for the native layout and bounded
consumer/generated-helper comparisons.

Reloading the found object from the lookup output after allocating its new
adapter removes the extra EBP save, but reloads the owner from the stack and
still emits 427 bytes. Naming the old adapter pointer delays the adapter
store without removing EBP; separating allocation from placement construction
produces the same delayed store. See `build/info-combo-work/reload.json` and
`placement-base.json`. Neither is needed in the matching context.
