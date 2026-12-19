#pragma once

#include "assets/TextureTokenManager.hpp"
#include "engine/TextureHandleValue.hpp"
#include "engine/SceneBase.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/design/Tile.hpp"

extern "C" const unsigned int title_color_vtable_anchor[];
extern "C" void __cdecl _invalid_parameter_noinfo();

class CDesignObjectBase;

namespace th105 {


struct UiDesignTree;

struct UiDesignTreeNode {
    UiDesignTreeNode *left;
    UiDesignTreeNode *parent;
    UiDesignTreeNode *right;
    unsigned int key;
    ::CDesignObjectBase *value;
    unsigned char color;
    unsigned char is_nil;
    unsigned char reserved_16[2];
};

struct UiDesignTreeIterator {
    UiDesignTree *owner;
    UiDesignTreeNode *node;
};

struct UiDesignTree {
    unsigned int reserved_00;
    UiDesignTreeNode *head;
    unsigned char reserved_08[0x0C];

    UiDesignTreeIterator find(const unsigned int *key);
};

typedef char UiDesignTreeNode_size_must_be_0x18[
    sizeof(UiDesignTreeNode) == 0x18 ? 1 : -1];
typedef char UiDesignTreeIterator_size_must_be_0x08[
    sizeof(UiDesignTreeIterator) == 0x08 ? 1 : -1];
typedef char UiDesignTree_size_must_be_0x14[
    sizeof(UiDesignTree) == 0x14 ? 1 : -1];

// Texture loaders return the same four-byte handle class the binder takes.
typedef DesignTextureHandle TextureHandleResult;

// In the pinned 1.06a target, 0x00702798 is the concrete
// CHandleManager<IDirect3DTexture9 *> instance.
// In particular, its eight cache cells begin at +0x64.
struct TitleResourceManager : CHandleManager4 {
    unsigned int *load_texture(
        unsigned int *result,
        const char *path,
        unsigned int *width,
        unsigned int *height);
    TextureHandleResult load_texture(
        const char *path, unsigned int *width, unsigned int *height)
    {
        unsigned int result;
        return *load_texture(&result, path, width, height);
    }
    TextureHandleResult create_text_texture(
        const char *text,
        const void *config,
        unsigned int width,
        unsigned int height,
        unsigned int *width_out,
        unsigned int *height_out);
    // The packed-token and handle-object overloads have identical bodies;
    // the linker folds them into one function at 0x404D70.
    unsigned char release_title_resource_handle(unsigned int handle);
    unsigned char release_title_resource_handle(DesignTextureHandle handle);
    // Releases a stored handle and clears it through the reference.
    void release_texture(DesignTextureHandle &handle)
    {
        release_title_resource_handle(handle);
        handle = 0;
    }
    void bind_texture(DesignTextureHandle handle, int stage);
    void get_texture_size(
        unsigned int handle, unsigned int *width, unsigned int *height);
};

extern TitleResourceManager g_title_resource_manager;

struct TitleDesignResource {
    typedef void (__thiscall *VirtualCleanup)(TitleDesignResource *self);
    typedef void (__thiscall *Prepare)(TitleDesignResource *self, int object_id);
    typedef void (__thiscall *Render)(TitleDesignResource *self);

    void **vtable;
    unsigned char reserved_04[0x1C];
    UiDesignTree object_tree;

    TitleDesignResource();
    ~TitleDesignResource();

    void bind_object(::CDesignObjectBase **result, int object_id);
    void bind_object_alt(::CDesignObjectBase **result, int object_id);
    __forceinline void find_object_into(::CDesignObjectBase **result, int object_id)
    {
        unsigned int key = object_id;
        UiDesignTreeIterator found = object_tree.find(&key);
        UiDesignTree &tree = object_tree;
        UiDesignTreeNode *head = tree.head;

        if (found.owner == 0 || found.owner != &tree)
            _invalid_parameter_noinfo();
        if (found.node == head) {
            *result = 0;
            return;
        }
        UiDesignTreeNode *node = found.node;
        if (found.owner == 0)
            _invalid_parameter_noinfo();
        if (node == found.owner->head)
            _invalid_parameter_noinfo();
        *result = node->value;
    }

    __forceinline ::CDesignObjectBase *find_object(int object_id)
    {
        unsigned int key = object_id;
        UiDesignTreeIterator found = object_tree.find(&key);

        if (found.owner == 0 || found.owner != &object_tree)
            _invalid_parameter_noinfo();
        if (found.node == object_tree.head)
            return 0;
        if (found.owner == 0)
            _invalid_parameter_noinfo();
        if (found.node == found.owner->head)
            _invalid_parameter_noinfo();
        return found.node->value;
    }

    __forceinline void virtual_cleanup()
    {
        reinterpret_cast<VirtualCleanup>(vtable[5])(this);
    }

    __forceinline void prepare(int object_id)
    {
        reinterpret_cast<Prepare>(vtable[8])(this, object_id);
    }

    __forceinline void render()
    {
        reinterpret_cast<Render>(vtable[9])(this);
    }

    __forceinline void load(const char *path)
    {
        typedef void (__thiscall *Load)(TitleDesignResource *, const char *);
        reinterpret_cast<Load>(vtable[4])(this, path);
    }
};

typedef char TitleDesignResource_size_must_be_0x34[
    sizeof(TitleDesignResource) == 0x34 ? 1 : -1];

class CTitle;

} // namespace th105
