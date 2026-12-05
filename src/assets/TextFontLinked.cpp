// Genuine font owner and rendering definitions in one VC8 CIL comparison input.
// This establishes a reproducible compiler context, not the original TU partition.
#include <stddef.h>

// Keep the VC8 placement allocation inline, but resolve the SDK deallocator
// from the COFF input so the deque unwind action keeps both call arguments.
#define __PLACEMENT_NEW_INLINE
inline void *__cdecl operator new(size_t, void *where) throw() { return where; }
void __cdecl operator delete(void *, void *) throw();

#include "TextFontOwner.cpp"
#define TH105_TEXT_FONT_LINKED
#include "TextFontRender.cpp"
#undef TH105_TEXT_FONT_LINKED
