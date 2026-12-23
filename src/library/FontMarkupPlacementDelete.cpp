#include <new>

// The SDK's placement delete.
typedef void (__cdecl *PlacementDelete)(void *, void *);
extern const PlacementDelete font_markup_placement_delete_sdk = &::operator delete;
