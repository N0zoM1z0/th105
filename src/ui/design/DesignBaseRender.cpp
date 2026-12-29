#include "DesignBaseLifetime.hpp"
#include "DesignObjects.hpp"

void CDesignBase::set_vertex_colors(const unsigned int *colors)
{
    for (std::list<CDesignObjectBase *>::iterator it = draw_order.begin(); it != draw_order.end();
         ++it) {
        (*it)->set_vertex_colors(colors);
    }
}

void CDesignBase::multiply_color(unsigned int color)
{
    for (std::list<CDesignObjectBase *>::iterator it = draw_order.begin(); it != draw_order.end();
         ++it) {
        (*it)->multiply_color(color);
    }
}

void CDesignBase::render_offset(float x, float y)
{
    while (draw_cursor != draw_order.end()) {
        (*draw_cursor)->render_offset(x, y);
        ++draw_cursor;
    }
    draw_cursor = draw_order.begin();
}

void CDesignBase::render()
{
    while (draw_cursor != draw_order.end()) {
        (*draw_cursor)->render();
        ++draw_cursor;
    }
    draw_cursor = draw_order.begin();
}

#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "DesignObjectLookup.cpp"
#endif

// Draw through the named object inclusively, then resume at its successor.
void CDesignBase::render_through(unsigned int object_id)
{
    ::CDesignObjectBase *last;
    find_object(&last, object_id);
    while (draw_cursor != draw_order.end()) {
        (*draw_cursor)->render();
        if (*draw_cursor == last) {
            ++draw_cursor;
            break;
        }
        ++draw_cursor;
    }
    if (draw_cursor == draw_order.end())
        draw_cursor = draw_order.begin();
}

void CDesignBase::render_offset_through(float x, float y, unsigned int object_id)
{
    ::CDesignObjectBase *last;
    find_object(&last, object_id);
    while (draw_cursor != draw_order.end()) {
        (*draw_cursor)->render_offset(x, y);
        if (*draw_cursor == last) {
            ++draw_cursor;
            break;
        }
        ++draw_cursor;
    }
    if (draw_cursor == draw_order.end())
        draw_cursor = draw_order.begin();
}
