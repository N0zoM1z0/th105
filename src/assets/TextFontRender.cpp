// JP1.06a native font rendering and actual file-local providers.
#include "TextFontOwner.hpp"
#include "GlyphTransform.hpp"

#include <new>
#include <deque>
#include <string.h>

#ifdef TH105_TEXT_FONT_LINKED
#ifndef TH105_SEPARATE_FONT_MARKUP
// Instantiate the checked insertion only where the tokenizer is defined.
template __forceinline void std::deque<std::string>::push_back(const std::string &);
#endif
extern template int std::string::compare(size_t, size_t, const char *, size_t) const;
extern template bool std::operator==(const std::string &, const char *);
extern template std::string &std::string::assign(const char *, size_t);
#endif
#ifdef TH105_FONT_MARKUP_CIL
extern template std::string **std::_Allocate(unsigned int, std::string **);
#endif

struct HWND__;

namespace th105 {

// Shift-JIS first bytes: 0x81..0x9F and 0xE0..0xFE start a two-byte character;
// 0xA0..0xDF are the single-byte half-width kana.
enum ShiftJisByte {
    ShiftJisFirstLead = 0x81,
    ShiftJisFirstKana = 0xa0,
    ShiftJisSecondLead = 0xe0,
    ShiftJisLeadEnd = 0xff
};


extern HWND__ *g_main_window;
extern "C" __declspec(dllimport) void *__stdcall SelectObject(HDC__ *, void *);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void *);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(HWND__ *, HDC__ *);


// ANSI Win32 TEXTMETRICA layout, 56 bytes in the pinned x86 SDK.
struct TextMetricsA {
    long height, ascent, descent, internal_leading, external_leading;
    long average_width, maximum_width, weight, overhang;
    long digitized_aspect_x, digitized_aspect_y;
    unsigned char first_char, last_char, default_char, break_char;
    unsigned char italic, underlined, struck_out, pitch_and_family, char_set;
};
typedef char TextMetricsSize[sizeof(TextMetricsA) == 56 ? 1 : -1];
extern "C" __declspec(dllimport) HFONT__ *__stdcall CreateFontA(
    int, int, int, int, int, unsigned long, unsigned long, unsigned long,
    unsigned long, unsigned long, unsigned long, unsigned long, unsigned long,
    const char *);
extern "C" __declspec(dllimport) HDC__ *__stdcall GetDC(HWND__ *);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(HDC__ *, TextMetricsA *);

enum {
    GdiShiftJisCharset = 128,
    GdiTrueTypePrecision = 4,
    GdiDefaultClipPrecision = 0,
    GdiProofQuality = 2,
    GdiFixedPitch = 1,
    GdiModernFamily = 0x30,
    GdiGray4Bitmap = 5
};

static void __stdcall start_text_render(TextFontOwner *font)
{
    font->render_font = CreateFontA(font->config.height, 0, 0, 0,
        font->config.weight, font->config.italic, 0, 0,
        GdiShiftJisCharset, GdiTrueTypePrecision, GdiDefaultClipPrecision,
        GdiProofQuality, GdiFixedPitch | GdiModernFamily, font->config.face_name);
    HWND__ *const &window = g_main_window;
    font->render_dc = GetDC(window);
    font->previous_font = static_cast<HFONT__ *>(SelectObject(font->render_dc, font->render_font));
    TextMetricsA metrics;
    GetTextMetricsA(font->render_dc, &metrics);
    font->font_ascent = metrics.ascent;
    font->pen_position.x = font->config.origin_x + font->config.outline;
    font->pen_position.y = font->config.origin_y + font->config.outline;
    font->accent = 0;
    font->ruby_open = 0;
    font->active_color_rows = font->base_color_rows;
    while (!font->markup_color_rows.empty()) {
        delete[] font->markup_color_rows.front();
        font->markup_color_rows.pop_front();
    }
}

// Kept in the renderer TU so LTCG can use its private ESI receiver.
static void __stdcall finish_text_render(TextFontOwner *font)
{
    while (!font->markup_color_rows.empty()) {
        delete[] font->markup_color_rows.front();
        font->markup_color_rows.pop_front();
    }
    DeleteObject(SelectObject(font->render_dc, font->previous_font));
    ReleaseDC(g_main_window, font->render_dc);
    font->previous_font = font->render_font = 0;
    font->render_dc = 0;
}

// Native x86 Win32 GLYPHMETRICS layout.
struct GlyphPoint {
    long x;
    long y;
};

struct GlyphMetrics {
    unsigned gmBlackBoxX;
    unsigned gmBlackBoxY;
    GlyphPoint gmptGlyphOrigin;
    short gmCellIncX;
    short gmCellIncY;
};

typedef char GlyphMetricsSize[sizeof(GlyphMetrics) == 20 ? 1 : -1];
typedef char GlyphOriginOffset[offsetof(GlyphMetrics, gmptGlyphOrigin) == 8 ? 1 : -1];
typedef char GlyphAdvanceOffset[offsetof(GlyphMetrics, gmCellIncX) == 16 ? 1 : -1];
extern "C" __declspec(dllimport) unsigned long __stdcall GetGlyphOutlineA(
    HDC__ *, unsigned, unsigned, GlyphMetrics *, unsigned, void *, const GlyphTransform *);

static void __stdcall draw_text_accent_dot(TextFontOwner *font, int center_x, int top_y)
{
    // Read the measurement DC on entry; the fetch reads it again below.
    HDC__ *query_dc = static_cast<HDC__ *const volatile &>(font->render_dc);
    int row_y = top_y;
    GlyphMetrics metrics = GlyphMetrics();
    const unsigned long bytes = GetGlyphOutlineA(query_dc, '.', GdiGray4Bitmap,
        &metrics, 0, 0, &g_text_accent_transform);
    if (bytes == 0xffffffffu)
        return;
    // The incoming Y is now held in row_y; reuse its slot for the measured height.
    top_y = static_cast<int>(metrics.gmBlackBoxY);
    const int &height = top_y;
    const int width = static_cast<int>(metrics.gmBlackBoxX);
    const unsigned stride = (bytes / metrics.gmBlackBoxY) & ~3u;
    const int bearing_top = font->font_ascent - metrics.gmptGlyphOrigin.y;
    if (height + bearing_top + row_y >= static_cast<int>(font->surface_height) ||
        bearing_top + row_y < 0 || bytes == 0)
        return;
    unsigned char *glyph = new unsigned char[bytes];
    unsigned char *coverage = glyph;
    GetGlyphOutlineA(font->render_dc, '.', GdiGray4Bitmap, &metrics, bytes, coverage,
        &g_text_accent_transform);
    // Rebase the incoming Y coordinate using the second query's origin.
    int &vertical = row_y;
    vertical = ((vertical - metrics.gmptGlyphOrigin.y) + font->font_ascent) *
        font->surface_pitch_dwords;
    vertical -= static_cast<int>(metrics.gmBlackBoxX >> 1);
    vertical += center_x;
    unsigned *destination = font->draw_pixels + vertical;
    if (font->active_color_rows) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                *destination = ((0x0ff00000u * *coverage++) & 0xff000000u) | *font->active_color_rows;
                ++destination;
            }
            coverage += stride - width;
            destination += font->surface_pitch_dwords - width;
        }
    } else {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const unsigned pixel = ((0x0ff00000u * *coverage) & 0xff000000u) | font->solid_rgb;
                *destination = pixel;
                ++coverage;
                ++destination;
            }
            coverage += stride - width;
            destination += font->surface_pitch_dwords - width;
        }
    }
    delete[] glyph;
}

static void __stdcall draw_font_glyph(TextFontOwner *font,
    unsigned character, unsigned *width_out, unsigned *height_out)
{
    GlyphMetrics metrics = {0};
    const unsigned long bytes = GetGlyphOutlineA(font->render_dc, character, GdiGray4Bitmap,
        &metrics, 0, 0, &g_text_glyph_transform);
    if (bytes == 0xffffffffu)
        return;
    const unsigned stride = (bytes / metrics.gmBlackBoxY) & ~3u;
    const int width = static_cast<int>(metrics.gmBlackBoxX);
    const int height = static_cast<int>(metrics.gmBlackBoxY);
    const int right = font->pen_position.x + metrics.gmptGlyphOrigin.x + width;
    const int bottom = font->font_ascent - metrics.gmptGlyphOrigin.y + font->pen_position.y + height;
    if (bottom >= static_cast<int>(font->surface_height))
        return;
    if (right > static_cast<int>(font->surface_width)) {
        if (!font->config.wrap)
            return;
        font->pen_position.x = font->config.origin_x + font->config.outline;
        font->pen_position.y += font->config.height + font->config.spacing_y;
    }
    if (bytes != 0) {
        unsigned char *glyph = new unsigned char[bytes];
        unsigned char *coverage = glyph;
        GetGlyphOutlineA(font->render_dc, character, GdiGray4Bitmap, &metrics, bytes, coverage,
            &g_text_glyph_transform);
        unsigned *destination = font->draw_pixels +
            (font->font_ascent - metrics.gmptGlyphOrigin.y + font->pen_position.y) * font->surface_pitch_dwords +
            font->pen_position.x + metrics.gmptGlyphOrigin.x;
        unsigned *color = font->active_color_rows;
        if (color) {
            color += font->font_ascent - metrics.gmptGlyphOrigin.y;
            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width; ++x) {
                    *destination = ((0x0ff00000u * *coverage++) & 0xff000000u) | *color;
                    ++destination;
                }
                coverage += stride - width;
                destination += font->surface_pitch_dwords - width;
                ++color;
            }
        } else {
            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width; ++x) {
                    *destination = ((0x0ff00000u * *coverage++) & 0xff000000u) | font->solid_rgb;
                    ++destination;
                }
                coverage += stride - width;
                destination += font->surface_pitch_dwords - width;
            }
        }
        delete[] glyph;
    }
    if (font->accent)
        th105::draw_text_accent_dot(font, font->pen_position.x + metrics.gmCellIncX / 2,
            font->pen_position.y - font->config.height);
    font->pen_position.x += metrics.gmCellIncX + font->config.spacing_x;
    if (width_out) {
        const unsigned extent = static_cast<unsigned>(right);
        *width_out = *width_out > extent ? *width_out : extent;
    }
    if (height_out) {
        const unsigned extent = static_cast<unsigned>(bottom);
        *height_out = *height_out > extent ? *height_out : extent;
    }
}

#ifdef TH105_FONT_MARKUP_CIL
// Keep the two color calls outlined while letting LTCG specialize their ABI.
#pragma auto_inline(off)
#endif
#ifdef TH105_FONT_MARKUP_PROVIDER
void __stdcall set_markup_color(TextFontOwner *, unsigned char, unsigned char, unsigned char);
#else
void __stdcall set_markup_color(TextFontOwner *font,
    unsigned char red, unsigned char green, unsigned char blue)
{
    if (font->base_color_rows) {
        font->markup_color_rows.push_front(new unsigned[font->config.height]);
        const int last = font->config.height - 1;
        for (int y = 0; y <= last; ++y) {
            unsigned *color = font->markup_color_rows.front();
            color[y] =
                (((red - font->config.gradient.top_red) * y / last +
                  font->config.gradient.top_red) << 16) |
                (((green - font->config.gradient.top_green) * y / last +
                  font->config.gradient.top_green) << 8) |
                ((blue - font->config.gradient.top_blue) * y / last +
                  font->config.gradient.top_blue);
        }
        font->active_color_rows = font->markup_color_rows.front();
    } else {
        font->solid_rgb = (red << 16) | (green << 8) | blue;
    }
}
#endif

static void __stdcall reset_markup_color(TextFontOwner *font)
{
    while (!font->markup_color_rows.empty()) {
        delete[] font->markup_color_rows.front();
        font->markup_color_rows.pop_front();
    }
    if (font->base_color_rows) {
        font->active_color_rows = font->base_color_rows;
    } else {
        font->solid_rgb =
            (font->config.gradient.top_red << 16) |
            (font->config.gradient.top_green << 8) |
            font->config.gradient.top_blue;
    }
}
#ifdef TH105_FONT_MARKUP_CIL
#pragma auto_inline(on)
#endif

struct TextSurfaceRows {
    unsigned height_pixels;
    int pitch_dwords;
};
static void __stdcall set_font_surface(TextFontOwner *, unsigned *, unsigned, TextSurfaceRows);
static unsigned char __cdecl decode_markup_hex(unsigned char);
#if !defined(TH105_TEXT_FONT_LINKED) || defined(TH105_FONT_MARKUP_PROVIDER) || defined(TH105_FONT_MARKUP_CIL)
// In a native object the SDK member itself keeps the public thiscall ABI.
// The file-local checked operation preserves the private string/index entry.
static char &__cdecl checked_markup_character(std::string *text, unsigned index)
{
    return text->at(index);
}
#endif

// The separate COFF parser keeps this register interface at the CIL call.
#ifdef TH105_SEPARATE_FONT_MARKUP
int __fastcall parse_text_markup(unsigned *height_out, TextFontOwner *font,
    const char *cursor, unsigned *width_out);
#else
#if defined(TH105_FONT_MARKUP_CIL)
// The renderer supplies the inherited alignment at the private LTCG call.
int __stdcall parse_text_markup(TextFontOwner *font, const char *cursor,
    unsigned *width_out, unsigned *height_out)
#elif defined(TH105_FONT_MARKUP_PROVIDER)
int __fastcall parse_text_markup(unsigned *height_out, TextFontOwner *font,
    const char *cursor, unsigned *width_out)
#else
static int __stdcall parse_text_markup(
    TextFontOwner *font, const char *cursor, unsigned *width_out, unsigned *height_out)
#endif
{
    std::deque<std::string> words;
    const char *close = strchr(cursor, '>');
    if (close) {
#ifdef TH105_FONT_MARKUP_PROVIDER
        const char *after_close = close + 1;
#endif
        const int length = static_cast<int>(close - cursor);
#ifdef TH105_FONT_MARKUP_PROVIDER
        const int capacity = static_cast<int>(after_close - cursor);
#else
        const int capacity = length + 1;
#endif
        char *buffer = new char[capacity];
        strncpy_s(buffer, capacity, cursor, length);
        buffer[length] = 0;
        char delimiters[] = " =\t\n";
        {
            char *context;
            char *token = strtok_s(buffer, delimiters, &context);
            while (token) {
                words.push_back(std::string(token));
                token = strtok_s(0, delimiters, &context);
            }
        }
        delete[] buffer;
        if (words[0].compare("br") == 0) {
            font->pen_position.x = font->config.origin_x + font->config.outline;
            font->pen_position.y += font->config.height + font->config.spacing_y;
        } else if (words[0].compare("ruby") == 0) {
            if (words.size() > 1) {
                font->ruby_start = font->pen_position;
                font->ruby_annotation = words[1];
                font->ruby_open = 1;
            }
        } else if (words[0] == "/ruby") {
            if (font->ruby_open) {
                TextFontOwner ruby;
                TextFontConfig config;
                const int ruby_height = font->config.height / 3;
                config.set_face(font->config.face_name);
                struct RubyColor { unsigned char blue, green, red; };
                const RubyColor color = {
                    font->config.gradient.top_blue, font->config.gradient.top_green,
                    font->config.gradient.top_red
                };
                config.gradient.top_blue = config.gradient.bottom_blue = color.blue;
                const int saved_y = font->ruby_start.y;
                config.height = ruby_height;
                config.gradient.top_red = config.gradient.bottom_red = color.red;
                config.gradient.top_green = config.gradient.bottom_green = color.green;
                if (saved_y >= ruby_height) {
                    const TextSurfaceRows rows = {font->surface_height, font->surface_pitch_dwords};
                    set_font_surface(&ruby, font->draw_pixels +
                        (saved_y - ruby_height) * rows.pitch_dwords + font->ruby_start.x,
                        font->surface_width, rows);
                    const int span = font->pen_position.x - font->config.spacing_x - font->ruby_start.x;
                    if (span > 0) {
                        const int length = static_cast<int>(font->ruby_annotation.size());
                        const char *const text = font->ruby_annotation.c_str();
                        int offset = 0;
                        int characters = 0;
                        while (offset < length) {
                            const unsigned char lead = static_cast<unsigned char>(text[offset]);
                            if (lead < ShiftJisFirstLead || (lead >= ShiftJisFirstKana && lead < ShiftJisSecondLead)) {
                            single_byte:
                                ++offset;
                            } else if (lead < ShiftJisFirstKana || (lead >= ShiftJisSecondLead && lead < ShiftJisLeadEnd)) {
                                offset += 2;
                            } else {
                                goto single_byte;
                            }
                            ++characters;
                        }
                        const int gap = (span - length * ruby_height / 2) / (characters + 1);
                        config.set_origin(gap, 0);
                        config.set_spacing(gap, 0);
                    }
                    ruby.configure(&config);
                    ruby.render_text(font->ruby_annotation.c_str(), width_out, height_out);
                }
                font->ruby_open = 0;
            }
        } else if (words[0] == "accent") {
            font->accent = 1;
        } else if (words[0] == "/accent") {
            font->accent = 0;
        } else if (words[0] == "color") {
            if (words.size() > 1) {
#if defined(TH105_TEXT_FONT_LINKED) && !defined(TH105_FONT_MARKUP_PROVIDER) && !defined(TH105_FONT_MARKUP_CIL)
                const unsigned char r = (decode_markup_hex(words[1].at(0)) << 4) | decode_markup_hex(words[1].at(1));
                const unsigned char g = (decode_markup_hex(words[1].at(2)) << 4) | decode_markup_hex(words[1].at(3));
                const unsigned char b = (decode_markup_hex(words[1].at(4)) << 4) | decode_markup_hex(words[1].at(5));
#else
                const unsigned char r =
                    (decode_markup_hex(checked_markup_character(&words[1], 0)) << 4) |
                    decode_markup_hex(checked_markup_character(&words[1], 1));
                const unsigned char g =
                    (decode_markup_hex(checked_markup_character(&words[1], 2)) << 4) |
                    decode_markup_hex(checked_markup_character(&words[1], 3));
                const unsigned char b =
                    (decode_markup_hex(checked_markup_character(&words[1], 4)) << 4) |
                    decode_markup_hex(checked_markup_character(&words[1], 5));
#endif
                set_markup_color(font, r, g, b);
            }
        } else if (words[0] == "/color") {
            reset_markup_color(font);
        }
        // The caller resumes at the character after the closing delimiter.
        return static_cast<int>((close + 1) - cursor);
    }
    return static_cast<int>(strlen(cursor));
}
#endif

static unsigned char *__stdcall blend_font_surface(TextFontOwner *, const unsigned *, unsigned *);
#ifndef TH105_FONT_MARKUP_PROVIDER
void TextFontOwner::render_text(const char *text, unsigned *width_out, unsigned *height_out)
{
    int offset = 0;
    struct __declspec(align(8)) RenderState {
        int length;
        unsigned *outline_scratch;
    };
    RenderState state = {static_cast<int>(strlen(text)), 0};
    if (config.outline != 0) {
        state.outline_scratch = new unsigned[surface_height * surface_pitch_dwords];
        memset(state.outline_scratch, 0, 4 * surface_height * surface_pitch_dwords);
        draw_pixels = state.outline_scratch;
    }
    if (width_out)
        *width_out = 0;
    if (height_out)
        *height_out = 0;
    start_text_render(this);

    while (state.length > offset) {
        const unsigned char lead = static_cast<unsigned char>(text[offset]);
        unsigned character;
        unsigned char consumed;
        if (lead < ShiftJisFirstLead || (lead >= ShiftJisFirstKana && lead < ShiftJisSecondLead)) {
        single_byte:
            character = static_cast<unsigned>(static_cast<int>(static_cast<signed char>(lead)));
            consumed = 1;
        } else if (lead < ShiftJisFirstKana || (lead >= ShiftJisSecondLead && lead < ShiftJisLeadEnd)) {
            // JP1.06a reads a DWORD before exchanging its low two bytes.
            unsigned packed;
            memcpy(&packed, text + offset, sizeof(packed));
            character = static_cast<unsigned char>(packed >> 8)
                | (static_cast<unsigned>(static_cast<unsigned char>(packed)) << 8);
            consumed = 2;
        } else {
            goto single_byte;
        }
        offset += consumed;
        switch (character) {
        case '<':
#ifdef TH105_SEPARATE_FONT_MARKUP
            offset += th105::parse_text_markup(height_out, this, text + offset, width_out);
#else
            offset += th105::parse_text_markup(this, text + offset, width_out, height_out);
#endif
            break;
        case 0:
            state.length = 0;
            break;
        default:
            if (state.length < offset)
                break;
            draw_font_glyph(this, character, width_out, height_out);
        }
    }

    finish_text_render(this);
    if (config.outline != 0) {
        blend_font_surface(this, state.outline_scratch, output_pixels);
        delete[] state.outline_scratch;
    }
}
#endif

static unsigned char __cdecl decode_markup_hex(unsigned char value)
{
    if (static_cast<unsigned char>(value - '0') <= 9)
        return static_cast<unsigned char>(value - '0');
    if (static_cast<unsigned char>(value - 'a') <= 5)
        return static_cast<unsigned char>(value - 'a' + 10);
    if (static_cast<unsigned char>(value - 'A') <= 5)
        return static_cast<unsigned char>(value - 'A' + 10);
    return 0;
}

#if defined(TH105_FONT_MARKUP_PROVIDER) || defined(TH105_FONT_MARKUP_CIL)
// The native ruby arm calls the separate surface setter at 0x00412359.
#pragma auto_inline(off)
#endif
static void __stdcall set_font_surface(TextFontOwner *font,
    unsigned *pixels, unsigned width, TextSurfaceRows rows)
{
    font->draw_pixels = font->output_pixels = pixels;
    font->surface_width = width;
    font->surface_height = rows.height_pixels;
    font->surface_pitch_dwords = rows.pitch_dwords;
}
#if defined(TH105_FONT_MARKUP_PROVIDER) || defined(TH105_FONT_MARKUP_CIL)
#pragma auto_inline(on)
#endif

static unsigned char *__stdcall blend_font_surface(TextFontOwner *font,
    const unsigned *source, unsigned *destination)
{
    const int height = static_cast<int>(font->surface_height);
    const int width = static_cast<int>(font->surface_width);
    const int pitch = font->surface_pitch_dwords;
    const int byte_pitch = pitch * 4;
    const unsigned char *from = reinterpret_cast<const unsigned char *>(source) + byte_pitch;
    unsigned char *to = reinterpret_cast<unsigned char *>(destination) + byte_pitch;
    for (int y = 1; y < height - 1; ++y) {
        int x = 1;
        from += 4;
        to += 4;
        for (; x < width - 1; ++x) {
            if (from[3]) {
                unsigned scale = from[3] + 33;
                if (scale >= 256)
                    scale = 256;
                to[3] = 255;
                to[0] = static_cast<unsigned char>((from[0] * scale) >> 8);
                to[1] = static_cast<unsigned char>((from[1] * scale) >> 8);
                to[2] = static_cast<unsigned char>((from[2] * scale) >> 8);
            } else {
                to[3] = from[-1];
                to[3] = to[3] > from[7] ? to[3] : from[7];
                to[3] = to[3] > from[3 - byte_pitch] ? to[3] : from[3 - byte_pitch];
                to[3] = to[3] > from[3 + byte_pitch] ? to[3] : from[3 + byte_pitch];
            }
            from += 4;
            to += 4;
        }
        from += (pitch - x) * 4;
        to += (pitch - x) * 4;
    }
    return to;
}

} // namespace th105
