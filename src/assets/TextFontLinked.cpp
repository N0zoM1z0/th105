// Genuine font owner and rendering definitions in one VC8 CIL comparison input.
// This establishes a reproducible compiler context, not the original TU partition.
#include "TextFontOwner.cpp"
#define TH105_TEXT_FONT_LINKED
#include "TextFontRender.cpp"
#undef TH105_TEXT_FONT_LINKED
