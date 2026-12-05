#include <new>

// Emit the pinned SDK's placement delete as COFF, without exposing its body
// to the font CIL inputs. The linked parser uses it during deque unwinding.
typedef void (__cdecl *PlacementDelete)(void *, void *);
extern const PlacementDelete font_markup_placement_delete_sdk = &::operator delete;
