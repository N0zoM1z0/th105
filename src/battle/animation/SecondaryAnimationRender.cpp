#include "SecondaryAnimationRender.hpp"
#include "battle/GlobalBattlePairState.hpp"
#include "engine/RenderModeManager.hpp"
#include "ui/scene/Title.hpp"

#include <stddef.h>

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

void SecondaryAnimationRenderRuntimeView::set_vertex_color(unsigned int color)
{
    int count = 2 * subdivision_count_04 * band_count_08 + 2;
    for (int index = 0; index < count; ++index)
        vertices[index].color = color;
}

void SecondaryAnimationRenderRuntimeView::update_secondary()
{
    int expired_segments;
    if (source_points.size() > static_cast<unsigned int>(subdivision_count_04)) {
        if (static_cast<signed char>(update_step_25) < 1)
            expired_segments = 1;
        else
            expired_segments = static_cast<signed char>(update_step_25);
    } else {
        expired_segments = static_cast<signed char>(update_step_25);
    }

    if (expired_segments != 0) {
        if (static_cast<int>(source_points.size()) > expired_segments) {
            source_points.pop_back();
            points.erase(
                points.end() - 2 * band_count_08 * expired_segments,
                points.end());
        } else {
            source_points.clear();
            points.clear();
        }
    }

    if (render_enabled_24 == 0)
        return;

    source_points.push_back(SecondaryAnimationPoint(
        owner_00->source_x,
        owner_00->source_y));

    SecondaryAnimationPoint zero(0.0f, 0.0f);
    SecondaryAnimationPoint normal;
    SecondaryAnimationPoint normalize_source0;
    SecondaryAnimationPoint shared_previous;
    SecondaryAnimationPoint shared_center;
    SecondaryAnimationPoint shared_tangent_a;
    SecondaryAnimationPoint shared_tangent_b;
    SecondaryAnimationPoint *shared_point1;
    SecondaryAnimationPoint *point0;
    switch (source_points.size()) {
    case 0:
        return;

    case 1:
        points.clear();
        points.push_back(source_points.front());
        points.push_back(source_points.front());
        return;

    case 2: {
        point0 = &source_points[0];
        SecondaryAnimationPoint *point1 = &source_points[1];
        float normal_source_x = source_points[0].y - source_points[1].y;
        float normal_source_y = source_points[1].x - source_points[0].x;
        normalize_source0.x = normal_source_x;
        normalize_source0.y = normal_source_y;
        D3DXVec2Normalize(&normal, &normalize_source0);

        points[0] += normal * half_width_10;
        points[1] -= normal * half_width_10;

        shared_previous.x = 0.0f;
        shared_previous.y = 0.0f;
        shared_tangent_a = shared_previous;
        shared_previous = *point1;
        for (int index = band_count_08 - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &shared_center,
                point0,
                &zero,
                point1,
                &shared_tangent_a,
                static_cast<float>(index) / band_count_08);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                shared_previous.y - shared_center.y, shared_center.x - shared_previous.x));
            normal *= half_width_10;
            points.push_back(shared_center + normal);
            points.push_back(shared_center - normal);
            shared_previous = shared_center;
        }
        return;
    }

    case 3: {
        point0 = &source_points[0];
        shared_point1 = &source_points[1];
        SecondaryAnimationPoint *point2 = &source_points[2];
        shared_tangent_a = source_points[2] - source_points[0];

        shared_previous.x = 0.0f;
        shared_previous.y = 0.0f;
        shared_tangent_b = shared_previous;

        points.erase(
            points.begin(),
            points.begin() + 2 * band_count_08);

        shared_previous = *point2;
        for (int index = band_count_08 - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &shared_center,
                shared_point1,
                &shared_tangent_a,
                point2,
                &shared_tangent_b,
                static_cast<float>(index) / band_count_08);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                shared_previous.y - shared_center.y, shared_center.x - shared_previous.x));
            normal *= half_width_10;
            points.push_back(shared_center + normal);
            points.push_back(shared_center - normal);
            shared_previous = shared_center;
        }

        for (int index = band_count_08 - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &shared_center,
                point0,
                &zero,
                shared_point1,
                &shared_tangent_a,
                static_cast<float>(index) / band_count_08);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                shared_previous.y - shared_center.y, shared_center.x - shared_previous.x));
            normal *= half_width_10;
            points.push_back(shared_center + normal);
            points.push_back(shared_center - normal);
            shared_previous = shared_center;
        }
        return;
    }

    default: {
        point0 = &source_points[0];
        shared_point1 = &source_points[1];
        SecondaryAnimationPoint *point2 = &source_points[2];
        shared_tangent_a = source_points[2] - source_points[0];
        shared_tangent_b = source_points[3] - source_points[1];

        points.erase(
            points.begin(),
            points.begin() + 2 * band_count_08);

        shared_previous = *point2;
        for (int index = band_count_08 - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &shared_center,
                shared_point1,
                &shared_tangent_a,
                point2,
                &shared_tangent_b,
                static_cast<float>(index) / band_count_08);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                shared_previous.y - shared_center.y, shared_center.x - shared_previous.x));
            normal *= half_width_10;
            points.push_back(shared_center + normal);
            points.push_back(shared_center - normal);
            shared_previous = shared_center;
        }

        for (int index = band_count_08 - 1; index >= 0; --index) {

            D3DXVec2Hermite(
                &shared_center,
                point0,
                &zero,
                shared_point1,
                &shared_tangent_a,
                static_cast<float>(index) / band_count_08);
            D3DXVec2Normalize(&normal, &SecondaryAnimationPoint(
                shared_previous.y - shared_center.y, shared_center.x - shared_previous.x));
            normal *= half_width_10;
            points.push_back(shared_center + normal);
            points.push_back(shared_center - normal);
            shared_previous = shared_center;
        }
        return;
    }
    }
}

SecondaryAnimationRenderRuntimeView::SecondaryAnimationRenderRuntimeView()
    : texture_handle(0), vertices(0)
{
}

SecondaryAnimationRenderRuntimeView::~SecondaryAnimationRenderRuntimeView()
{
    if (vertices != 0) {
        delete[] vertices;
        vertices = 0;
    }
}

void SecondaryAnimationRenderRuntimeView::initialize(
    SecondaryAnimationOwnerRuntimeView *owner,
    const SecondaryAnimationFrameRuntimeView *frame,
    float half_width,
    int subdivision_count,
    int band_count,
    int blend_mode)
{
    owner_00 = owner;
    half_width_10 = half_width;
    subdivision_count_04 = subdivision_count;
    band_count_08 = band_count;
    blend_mode_14 = blend_mode;

    source_points.clear();
    points.clear();

    SecondaryAnimationPoint source;
    source.x = owner_00->source_x;
    source.y = owner_00->source_y;
    source_points.push_back(source);
    points.push_back(source_points.front());
    points.push_back(source_points.front());

    elapsed = -1;
    texture_handle =
        owner_00->texture_handles->at(frame->texture_index);
    unsigned int texture_width;
    unsigned int texture_height;
    g_title_resource_manager.get_texture_size(
        texture_handle, &texture_width, &texture_height);
    texture_u_extent =
        static_cast<float>(frame->texture_width_10) / texture_width;
    texture_v_extent =
        static_cast<float>(frame->texture_height_12) / texture_height;

    int vertex_count =
        2 * subdivision_count_04 * band_count_08 + 2;
    vertices = new SpriteVertex28[vertex_count];
    for (int i = 0; i < vertex_count; ++i) {
        vertices[i].z = 0.0f;
        vertices[i].rhw = 1.0f;
        vertices[i].color = ~0u;
    }
    for (int i = 0; i < vertex_count; i += 2) {
        vertices[i].u = 0.0f;
        vertices[i + 1].u = texture_u_extent;
    }

    render_enabled_24 = 1;
    update_step_25 = 0;
}

/*
 * The target class is 0x54 bytes.  The two checked deques are native VC8
 * members; keeping them typed is what reproduces the shared at/push/tidy
 * helper family used by both initialize() and render_secondary().
 */
struct SecondaryAnimationRenderLayoutChecks {
    unsigned char reserved_00[0x14];
    int blend_mode_14;
    unsigned int reserved_18;
    float texture_v_extent;
    unsigned int texture_handle;
    unsigned char reserved_24[0x18];
    std::deque<SecondaryAnimationPoint> points;
    SpriteVertex28 *vertices;
};

void SecondaryAnimationRenderRuntimeView::render_secondary()
{
    unsigned int point_count = points.size();
    if (point_count <= 2)
        return;

    float x_offset = g_global_battle_setup_state.source_0c;
    float y_origin = g_global_battle_setup_state.source_10;
    float scale = g_global_battle_setup_state.mirrored_14;
    for (unsigned int i = 0; i < point_count; ++i) {
        vertices[i].x = (points[i].x + x_offset) * scale;
        vertices[i].y = (y_origin - points[i].y) * scale;
    }

    for (unsigned int i = 0; i < point_count; i += 2) {
        float v = static_cast<float>(i) /
            static_cast<float>(point_count) * texture_v_extent;
        vertices[i + 1].v = v;
        vertices[i].v = vertices[i + 1].v;
    }

    g_render_mode_manager.set_blend_mode(blend_mode_14);
    g_render_mode_manager.set_mode(2);
    g_render_mode_manager.submit_textured_primitive(
        texture_handle,
        5,
        point_count - 2,
        vertices,
        sizeof(SpriteVertex28),
        0x144);
    g_render_mode_manager.set_mode(1);
}

typedef char SecondaryAnimationPoint_size[
    sizeof(SecondaryAnimationPoint) == 0x08 ? 1 : -1];


typedef char SecondaryAnimationRenderRuntimeView_size[
    sizeof(SecondaryAnimationRenderRuntimeView) == 0x54 ? 1 : -1];
typedef char SecondaryAnimationRenderRuntimeView_points_offset[
    offsetof(SecondaryAnimationRenderLayoutChecks, points) == 0x3c ? 1 : -1];
typedef char SecondaryAnimationRenderRuntimeView_vertices_offset[
    offsetof(SecondaryAnimationRenderLayoutChecks, vertices) == 0x50 ? 1 : -1];

} // namespace th105
