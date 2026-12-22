#include "SecondaryAnimationRender.hpp"
#include "battle/animation/AttackObject.hpp"
#include "battle/BattleCamera.hpp"
#include "engine/CRenderer.hpp"
#include "ui/scene/Title.hpp"

#include <stddef.h>
#include "engine/D3DRenderStates.hpp"

namespace th105 {

extern "C" SecondaryAnimationPoint *__stdcall D3DXVec2Hermite(
    SecondaryAnimationPoint *destination,
    const SecondaryAnimationPoint *point1,
    const SecondaryAnimationPoint *tangent1,
    const SecondaryAnimationPoint *point2,
    const SecondaryAnimationPoint *tangent2,
    float amount);
extern "C" SecondaryAnimationPoint *__stdcall D3DXVec2Normalize(
    SecondaryAnimationPoint *destination,
    const SecondaryAnimationPoint *source);

void SecondaryAnimation::set_vertex_color(unsigned int color)
{
    int count = 2 * sample_span_limit * subdivisions_per_span + 2;
    for (int index = 0; index < count; ++index)
        vertices[index].color = color;
}

void SecondaryAnimation::update_secondary()
{
    int expired_spans;
    if (motion_samples.size() > static_cast<unsigned int>(sample_span_limit)) {
        if (span_expiry_step < 1)
            expired_spans = 1;
        else
            expired_spans = span_expiry_step;
    } else {
        expired_spans = span_expiry_step;
    }

    if (expired_spans != 0) {
        if (static_cast<int>(motion_samples.size()) > expired_spans) {
            motion_samples.pop_back();
            strip_edge_points.erase(
                strip_edge_points.end() - 2 * subdivisions_per_span * expired_spans,
                strip_edge_points.end());
        } else {
            motion_samples.clear();
            strip_edge_points.clear();
        }
    }

    // Stop adding samples without hiding the strip that remains.
    if (append_samples == 0)
        return;

    // Keep the newest sample and strip vertices at the front.
    motion_samples.push_front(SecondaryAnimationPoint(
        owner->position_x,
        owner->position_y));

    SecondaryAnimationPoint zero(0.0f, 0.0f);
    SecondaryAnimationPoint normal;
    SecondaryAnimationPoint first_edge_normal;
    SecondaryAnimationPoint previous_center;
    SecondaryAnimationPoint center;
    SecondaryAnimationPoint start_tangent;
    SecondaryAnimationPoint end_tangent;
    SecondaryAnimationPoint *second_sample;
    SecondaryAnimationPoint *first_sample;
    switch (motion_samples.size()) {
    case 0:
        return;

    case 1:
        strip_edge_points.clear();
        strip_edge_points.push_front(motion_samples.front());
        strip_edge_points.push_front(motion_samples.front());
        return;

    case 2: {
        first_sample = &motion_samples[0];
        SecondaryAnimationPoint *second_sample = &motion_samples[1];
        float normal_source_x = motion_samples[0].y - motion_samples[1].y;
        float normal_source_y = motion_samples[1].x - motion_samples[0].x;
        first_edge_normal.x = normal_source_x;
        first_edge_normal.y = normal_source_y;
        D3DXVec2Normalize(&normal, &first_edge_normal);

        strip_edge_points[0] += normal * half_width;
        strip_edge_points[1] -= normal * half_width;

        previous_center.x = 0.0f;
        previous_center.y = 0.0f;
        start_tangent = previous_center;
        previous_center = *second_sample;
        for (int index = subdivisions_per_span - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &center,
                first_sample,
                &zero,
                second_sample,
                &start_tangent,
                static_cast<float>(index) / subdivisions_per_span);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                previous_center.y - center.y, center.x - previous_center.x));
            normal *= half_width;
            strip_edge_points.push_front(center + normal);
            strip_edge_points.push_front(center - normal);
            previous_center = center;
        }
        return;
    }

    case 3: {
        first_sample = &motion_samples[0];
        second_sample = &motion_samples[1];
        SecondaryAnimationPoint *third_sample = &motion_samples[2];
        start_tangent = motion_samples[2] - motion_samples[0];

        previous_center.x = 0.0f;
        previous_center.y = 0.0f;
        end_tangent = previous_center;

        strip_edge_points.erase(
            strip_edge_points.begin(),
            strip_edge_points.begin() + 2 * subdivisions_per_span);

        previous_center = *third_sample;
        for (int index = subdivisions_per_span - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &center,
                second_sample,
                &start_tangent,
                third_sample,
                &end_tangent,
                static_cast<float>(index) / subdivisions_per_span);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                previous_center.y - center.y, center.x - previous_center.x));
            normal *= half_width;
            strip_edge_points.push_front(center + normal);
            strip_edge_points.push_front(center - normal);
            previous_center = center;
        }

        for (int index = subdivisions_per_span - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &center,
                first_sample,
                &zero,
                second_sample,
                &start_tangent,
                static_cast<float>(index) / subdivisions_per_span);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                previous_center.y - center.y, center.x - previous_center.x));
            normal *= half_width;
            strip_edge_points.push_front(center + normal);
            strip_edge_points.push_front(center - normal);
            previous_center = center;
        }
        return;
    }

    default: {
        first_sample = &motion_samples[0];
        second_sample = &motion_samples[1];
        SecondaryAnimationPoint *third_sample = &motion_samples[2];
        start_tangent = motion_samples[2] - motion_samples[0];
        end_tangent = motion_samples[3] - motion_samples[1];

        strip_edge_points.erase(
            strip_edge_points.begin(),
            strip_edge_points.begin() + 2 * subdivisions_per_span);

        previous_center = *third_sample;
        for (int index = subdivisions_per_span - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &center,
                second_sample,
                &start_tangent,
                third_sample,
                &end_tangent,
                static_cast<float>(index) / subdivisions_per_span);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                previous_center.y - center.y, center.x - previous_center.x));
            normal *= half_width;
            strip_edge_points.push_front(center + normal);
            strip_edge_points.push_front(center - normal);
            previous_center = center;
        }

        for (int index = subdivisions_per_span - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &center,
                first_sample,
                &zero,
                second_sample,
                &start_tangent,
                static_cast<float>(index) / subdivisions_per_span);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                previous_center.y - center.y, center.x - previous_center.x));
            normal *= half_width;
            strip_edge_points.push_front(center + normal);
            strip_edge_points.push_front(center - normal);
            previous_center = center;
        }
        return;
    }
    }
}

SecondaryAnimation::SecondaryAnimation()
    : texture_handle(0), vertices(0)
{
}

SecondaryAnimation::~SecondaryAnimation()
{
    if (vertices != 0) {
        delete[] vertices;
        vertices = 0;
    }
}

void SecondaryAnimation::initialize(
    ::AnimationObject *object,
    const CharacterFrameData *frame,
    float half_width,
    int sample_span_limit,
    int subdivisions_per_span,
    int blend_mode)
{
    owner = object;
    this->half_width = half_width;
    this->sample_span_limit = sample_span_limit;
    this->subdivisions_per_span = subdivisions_per_span;
    this->blend_mode = blend_mode;

    motion_samples.clear();
    strip_edge_points.clear();

    SecondaryAnimationPoint source;
    source.x = owner->position_x;
    source.y = owner->position_y;
    motion_samples.push_front(source);
    strip_edge_points.push_front(motion_samples.front());
    strip_edge_points.push_front(motion_samples.front());

    unread_frame_marker = -1;
    texture_handle =
        owner->texture_handles->at(static_cast<short>(frame->texture_index_bits));
    unsigned int texture_width;
    unsigned int texture_height;
    g_title_resource_manager.get_texture_size(
        texture_handle, &texture_width, &texture_height);
    texture_u_extent =
        static_cast<float>(static_cast<short>(frame->texture_width_bits)) / texture_width;
    texture_v_extent =
        static_cast<float>(static_cast<short>(frame->texture_height_bits)) / texture_height;

    int vertex_count =
        2 * this->sample_span_limit * this->subdivisions_per_span + 2;
    vertices = new SpriteVertex[vertex_count];
    for (int i = 0; i < vertex_count; ++i) {
        vertices[i].z = 0.0f;
        vertices[i].rhw = 1.0f;
        vertices[i].color = ~0u;
    }
    for (int i = 0; i < vertex_count; i += 2) {
        vertices[i].u = 0.0f;
        vertices[i + 1].u = texture_u_extent;
    }

    append_samples = 1;
    span_expiry_step = 0;
}

void SecondaryAnimation::render_secondary()
{
    unsigned int point_count = strip_edge_points.size();
    if (point_count <= 2)
        return;

    float x_offset = g_battle_camera.offset_x;
    float y_origin = g_battle_camera.offset_y;
    float scale = g_battle_camera.scale;
    for (unsigned int i = 0; i < point_count; ++i) {
        vertices[i].x = (strip_edge_points[i].x + x_offset) * scale;
        vertices[i].y = (y_origin - strip_edge_points[i].y) * scale;
    }

    for (unsigned int i = 0; i < point_count; i += 2) {
        float v = static_cast<float>(i) /
            static_cast<float>(point_count) * texture_v_extent;
        vertices[i + 1].v = v;
        vertices[i].v = vertices[i + 1].v;
    }

    g_renderer.set_blend_mode(blend_mode);
    g_renderer.set_sampler_filter(D3DFilterLinear);
    g_renderer.submit_textured_primitive(
        texture_handle,
        D3DPrimitiveTriangleStrip,
        point_count - 2,
        vertices,
        sizeof(SpriteVertex),
        D3DVertexScreenColorTexture);
    g_renderer.set_sampler_filter(D3DFilterPoint);
}

typedef char SecondaryAnimationPoint_size[
    sizeof(SecondaryAnimationPoint) == 0x08 ? 1 : -1];

} // namespace th105
