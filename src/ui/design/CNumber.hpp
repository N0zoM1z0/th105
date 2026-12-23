#pragma once

#include "Tile.hpp"

#include <new>
#include "ui/design/DesignNumberRender.hpp"

class CNumber;
class CDesignBase;

namespace th105 {
using ::CNumber;
struct INumberValue;
} // namespace th105

// CNumber, 0xCC bytes, at CMenuConnect +0x108. The tile at +0x28 is built
// before the value adapter is cleared.
class CNumber : public IColor {
public:
    CNumber()
    {
        typedef char FormatOffsets[offsetof(CNumber, glyph_columns) == 0x14 &&
                                           offsetof(CNumber, integer_digit_count) == 0x18 &&
                                           offsetof(CNumber, fractional_digit_count) == 0x1c &&
                                           offsetof(CNumber, positive_sign_mode) == 0x20
                                       ? 1
                                       : -1];
        typedef char ValueOffset[offsetof(CNumber, displayed_value) == 0x24 ? 1 : -1];
        typedef char TileOffset[offsetof(CNumber, tile) == 0x28 ? 1 : -1];
        displayed_value = 0;
    }
    virtual ~CNumber()
    {
        if (displayed_value != 0)
            operator delete(displayed_value);
    }
    virtual void set_color(unsigned int);
    virtual void set_vertex_colors(const unsigned int *);
    virtual void multiply_color(unsigned int);

    void initialize(th105::DesignTextureHandle texture, int left, int top, int right, int bottom,
                    int columns, float spacing, int integer_digits, int fractional_digits,
                    int show_positive_sign);
    void render(int value, float x, float y, int digits, char show_positive_sign);

    template <typename T> void bind_value(T sample);

private:
    friend class CDesignBase;
    friend void __stdcall th105::render_bound(CNumber *number, float x, float y);
    friend void __stdcall th105::render_floating(CNumber *number, float value, float x, float y,
                                                 int integer_digits, int fractional_digits,
                                                 char show_positive_sign);
    float glyph_width;
    float glyph_spacing;
    float horizontal_scale;
    float unread_scale; // Initialized to one; no consumer confirmed.
    int glyph_columns;
    int integer_digit_count;
    int fractional_digit_count;
    unsigned char positive_sign_mode;
    th105::INumberValue *displayed_value; // Owns the adapter, not its sample.
    CTile tile;
};

namespace th105 {

// RTTI proves a zero-offset INumberValue base. Slots 0/4 read the binding;
// CNumber releases the adapter directly, without a virtual destructor call.
struct INumberValue {
    virtual int get_integer() = 0;
    virtual float get_floating() = 0;
};

template <typename T> class TNumberValue : public INumberValue {
public:
    explicit TNumberValue(T source) : sample(source) {}
    virtual int get_integer() { return static_cast<int>(*sample); }
    virtual float get_floating() { return static_cast<float>(*sample); }

private:
    T sample;
};

typedef char TNumberValue_intptr_size_must_be_0x08[sizeof(TNumberValue<int *>) == 0x08 ? 1 : -1];

} // namespace th105

template <typename T> void CNumber::bind_value(T sample)
{
    if (displayed_value)
        operator delete(displayed_value);
    displayed_value = new th105::TNumberValue<T>(sample);
}

typedef char CNumber_size_must_be_0xcc[sizeof(CNumber) == 0xCC ? 1 : -1];
