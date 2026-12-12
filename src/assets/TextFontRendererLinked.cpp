// Keep the renderer and parser together so VC8 can inherit stack alignment.
#include <stddef.h>
#define __PLACEMENT_NEW_INLINE
inline void *__cdecl operator new(size_t, void *where) throw() { return where; }
void __cdecl operator delete(void *, void *) throw();

#include <string>

// The string grower retries through the ordinary allocator member on failure.
extern template char *std::allocator<char>::allocate(size_type);

#define TH105_TEXT_FONT_LINKED
#define TH105_FONT_MARKUP_CIL
#include "TextFontRender.cpp"
