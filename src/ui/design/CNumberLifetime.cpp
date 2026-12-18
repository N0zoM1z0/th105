#include "ui/design/CNumberLifetime.hpp"
#include "DesignObjects.hpp"

void CNumber::set_color(unsigned int color)
{
    tile.set_color(color);
}

void CNumber::set_vertex_colors(const unsigned int *colors)
{
    tile.set_vertex_colors(colors);
}

void CNumber::multiply_color(unsigned int color)
{
    tile.multiply_color(color);
}

#include "DesignNumberConstructor.cpp"
