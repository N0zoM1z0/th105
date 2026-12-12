#pragma once

#include "engine/ColorInterface.hpp"
#include "engine/TextureHandleValue.hpp"
#include <list>
#include <map>
#include <new>
#include <vector>
#include <stddef.h>

class CDesignObjectBase;

namespace th105 {

struct UiDesignObject;

// The primary IColor interface contributes its vptr. The native vector at +4
// contains an allocator subobject before its three pointers at +8/+C/+10.
// The loader passes this+4 to vector operations; all three lifetime bodies
// retain complete canonical matches with the native container.
typedef ::IColor DesignColorLifetimeView;

} // namespace th105

// The native RTTI names this class at global scope.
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
    void find_object(th105::UiDesignObject **object, int object_id);
    void bind_object_alt(th105::UiDesignObject **object, int object_id);

    std::vector<th105::DesignTextureHandle> texture_handles_04;
    std::list< ::CDesignObjectBase *> objects_14;
    std::map<unsigned int, ::CDesignObjectBase *> object_tree_20;
    std::list< ::CDesignObjectBase *>::iterator current_2c;
};

namespace th105 {
using ::CDesignBase;

typedef char DesignColorLifetimeView_size_must_be_0x04[
    sizeof(DesignColorLifetimeView) == 0x04 ? 1 : -1];
typedef char DesignHandleVector_size_must_be_0x10[
    sizeof(std::vector<DesignTextureHandle>) == 0x10 ? 1 : -1];
typedef char DesignTextureHandle_size_must_be_0x04[
    sizeof(DesignTextureHandle) == 0x04 ? 1 : -1];
typedef char DesignTextureHandle_value_offset_must_be_0x00[
    offsetof(DesignTextureHandle, value) == 0 ? 1 : -1];
typedef char CDesignBase_size_must_be_0x34[
    sizeof(CDesignBase) == 0x34 ? 1 : -1];
typedef char CDesignBase_handle_vector_offset_must_be_0x04[
    offsetof(CDesignBase, texture_handles_04) == 0x04 ? 1 : -1];
typedef char CDesignBase_object_list_offset_must_be_0x14[
    offsetof(CDesignBase, objects_14) == 0x14 ? 1 : -1];
typedef char CDesignBase_object_tree_offset_must_be_0x20[
    offsetof(CDesignBase, object_tree_20) == 0x20 ? 1 : -1];
typedef char CDesignBase_current_offset_must_be_0x2c[
    offsetof(CDesignBase, current_2c) == 0x2c ? 1 : -1];

} // namespace th105
