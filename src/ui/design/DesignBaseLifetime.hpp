#pragma once

#include "engine/ColorInterface.hpp"
#include "engine/TextureHandleValue.hpp"
#include <list>
#include <map>
#include <new>
#include <vector>
#include <stddef.h>

class CDesignObjectBase;

// The native RTTI names this class at global scope. The IColor vptr precedes
// the texture vector at +4; the loader passes that member to vector operations.
class CDesignBase : public IColor {
public:
    // Default construction and virtual destruction are both implicit.
    // Deliberately implicit virtual destructor.  The current target does not
    // republish the derived vptr at normal-destruction entry; VC8's implicit
    // special member reproduces that lifetime exactly.

    virtual void set_color(unsigned int);
    virtual void set_vertex_colors(const unsigned int *);
    virtual void multiply_color(unsigned int);
    virtual void load(const char *path);
    virtual void virtual_cleanup();
    virtual void render_offset_through(float x, float y, unsigned int object_id);
    virtual void render_offset(float x, float y);
    virtual void render_through(unsigned int object_id);
    virtual void render();
    void find_object(::CDesignObjectBase **object, int object_id);
    // find_object as LTCG inlines it into the scenario select constructor.
    __forceinline void find_object_inlined(::CDesignObjectBase **object, int object_id)
    {
        std::map<unsigned int, ::CDesignObjectBase *>::iterator it = objects_by_id.find(object_id);
        if (it == objects_by_id.end())
            *object = 0;
        else
            *object = it->second;
    }
    void bind_object_alt(::CDesignObjectBase **object, int object_id);

    std::vector<th105::DesignTextureHandle> texture_handles;
    // Objects live in draw order; nonzero IDs index borrowed pointers.
    std::list< ::CDesignObjectBase *> draw_order;
    std::map<unsigned int, ::CDesignObjectBase *> objects_by_id;
    std::list< ::CDesignObjectBase *>::iterator draw_cursor; // Next object in a split draw.
};

namespace th105 {
using ::CDesignBase;

typedef char DesignColorInterface_size_must_be_0x04[
    sizeof(::IColor) == 0x04 ? 1 : -1];
typedef char DesignHandleVector_size_must_be_0x10[
    sizeof(std::vector<DesignTextureHandle>) == 0x10 ? 1 : -1];
typedef char DesignTextureHandle_size_must_be_0x04[
    sizeof(DesignTextureHandle) == 0x04 ? 1 : -1];
typedef char DesignTextureHandle_value_offset_must_be_0x00[
    offsetof(DesignTextureHandle, value) == 0 ? 1 : -1];
typedef char CDesignBase_size_must_be_0x34[
    sizeof(CDesignBase) == 0x34 ? 1 : -1];
typedef char CDesignBase_handle_vector_offset_must_be_0x04[
    offsetof(CDesignBase, texture_handles) == 0x04 ? 1 : -1];
typedef char CDesignBase_object_list_offset_must_be_0x14[
    offsetof(CDesignBase, draw_order) == 0x14 ? 1 : -1];
typedef char CDesignBase_object_tree_offset_must_be_0x20[
    offsetof(CDesignBase, objects_by_id) == 0x20 ? 1 : -1];
typedef char CDesignBase_current_offset_must_be_0x2c[
    offsetof(CDesignBase, draw_cursor) == 0x2c ? 1 : -1];

} // namespace th105
