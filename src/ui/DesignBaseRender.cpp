#include "DesignBaseLifetime.hpp"
#include "DesignObjects.hpp"

void CDesignBase::set_vertex_colors(const unsigned int *colors)
{
    for (std::list<CDesignObjectBase *>::iterator it = objects_14.begin();
         it != objects_14.end(); ++it) {
        (*it)->set_vertex_colors(colors);
    }
}

void CDesignBase::multiply_color(unsigned int color)
{
    for (std::list<CDesignObjectBase *>::iterator it = objects_14.begin();
         it != objects_14.end(); ++it) {
        (*it)->multiply_color(color);
    }
}

void CDesignBase::render_offset(float x, float y)
{
    while (current_2c != objects_14.end()) {
        (*current_2c)->render_offset(x, y);
        ++current_2c;
    }
    current_2c = objects_14.begin();
}

void CDesignBase::render()
{
    while (current_2c != objects_14.end()) {
        (*current_2c)->render();
        ++current_2c;
    }
    current_2c = objects_14.begin();
}

#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "DesignObjectLookup.cpp"
#endif

void CDesignBase::render_through(unsigned int object_id)
{
    th105::UiDesignObject *last;
    find_object(&last, object_id);
    while (current_2c != objects_14.end()) {
        (*current_2c)->render();
        if (reinterpret_cast<th105::UiDesignObject *>(*current_2c) == last) {
            ++current_2c;
            break;
        }
        ++current_2c;
    }
    if (current_2c == objects_14.end())
        current_2c = objects_14.begin();
}

void CDesignBase::render_offset_through(float x, float y, unsigned int object_id)
{
    th105::UiDesignObject *last;
    find_object(&last, object_id);
    while (current_2c != objects_14.end()) {
        (*current_2c)->render_offset(x, y);
        if (reinterpret_cast<th105::UiDesignObject *>(*current_2c) == last) {
            ++current_2c;
            break;
        }
        ++current_2c;
    }
    if (current_2c == objects_14.end())
        current_2c = objects_14.begin();
}
