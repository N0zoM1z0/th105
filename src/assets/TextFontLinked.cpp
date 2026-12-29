#include <stddef.h>

// The deque unwind action calls the SDK deallocator.
#define __PLACEMENT_NEW_INLINE
inline void *__cdecl operator new(size_t, void *where) throw()
{
    return where;
}
void __cdecl operator delete(void *, void *) throw();

#include "TextFontOwner.cpp"
#define TH105_TEXT_FONT_LINKED
#include "TextFontRender.cpp"
#undef TH105_TEXT_FONT_LINKED
