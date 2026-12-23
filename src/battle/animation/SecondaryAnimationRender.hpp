#pragma once

#include "battle/animation/EffectSprite.hpp"
#include "battle/animation/PatResourceContracts.hpp"

class AnimationObject;

#include <deque>
#include <stddef.h>
#include <vector>

namespace th105 {

struct SecondaryAnimationPoint {
    float x;
    float y;

    SecondaryAnimationPoint() {}

    SecondaryAnimationPoint(float x_value, float y_value) : x(x_value), y(y_value) {}

    SecondaryAnimationPoint operator+(const SecondaryAnimationPoint &other) const
    {
        return SecondaryAnimationPoint(x + other.x, y + other.y);
    }

    SecondaryAnimationPoint operator-(const SecondaryAnimationPoint &other) const
    {
        return SecondaryAnimationPoint(x - other.x, y - other.y);
    }

    SecondaryAnimationPoint operator*(float scale) const
    {
        return SecondaryAnimationPoint(x * scale, y * scale);
    }

    SecondaryAnimationPoint &operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        return *this;
    }

    SecondaryAnimationPoint &operator+=(const SecondaryAnimationPoint &other)
    {
        x += other.x;
        y += other.y;
        return *this;
    }

    SecondaryAnimationPoint &operator-=(const SecondaryAnimationPoint &other)
    {
        x -= other.x;
        y -= other.y;
        return *this;
    }
};

class SecondaryAnimation {
public:
    SecondaryAnimation();
    ~SecondaryAnimation();

    void initialize(::AnimationObject *object, const CharacterFrameData *frame, float half_width,
                    int sample_span_limit, int subdivisions_per_span, int blend_mode);
    void update_secondary();
    void render_secondary();
    void set_vertex_color(unsigned int color);
    void set_sampling(unsigned char append, unsigned char expire)
    {
        append_samples = append;
        span_expiry_step = static_cast<signed char>(expire);
    }

private:
    friend struct SecondaryAnimationLayout;

    // The ribbon borrows the object it trails and a handle from that object.
    ::AnimationObject *owner;
    int sample_span_limit;
    int subdivisions_per_span;
    int unread_frame_marker; // Initialized to -1; no confirmed reader.
    float half_width;
    int blend_mode;
    float texture_u_extent;
    float texture_v_extent;
    DesignTextureHandle texture_handle;
    unsigned char append_samples;
    signed char span_expiry_step;
    std::deque<SecondaryAnimationPoint> motion_samples;
    std::deque<SecondaryAnimationPoint> strip_edge_points;
    SpriteVertex *vertices;
};

struct SecondaryAnimationLayout {
    typedef char
        ExpectedLayout[sizeof(SecondaryAnimation) == 0x54 &&
                               offsetof(SecondaryAnimation, sample_span_limit) == 0x04 &&
                               offsetof(SecondaryAnimation, subdivisions_per_span) == 0x08 &&
                               offsetof(SecondaryAnimation, append_samples) == 0x24 &&
                               offsetof(SecondaryAnimation, span_expiry_step) == 0x25 &&
                               offsetof(SecondaryAnimation, motion_samples) == 0x28 &&
                               offsetof(SecondaryAnimation, strip_edge_points) == 0x3c &&
                               offsetof(SecondaryAnimation, vertices) == 0x50
                           ? 1
                           : -1];
};

} // namespace th105
