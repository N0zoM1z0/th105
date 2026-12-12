// JP1.06a binary design loader and source-visible gauge initialization.
// Source-present only; EH/TU/private-ABI comparison remains open.
// See docs/DESIGN_BASE_LOADER_SOURCE_2026_10_21.md.
#define TH105_FILE_READER_OWNER_DTOR_VISIBLE
#include "DesignBaseLifetime.hpp"
#include "DesignTextureRectangle.hpp"
#include "assets/FileReader.hpp"
#include "ui/Title.hpp"
#include "ui/Tile.hpp"
#include "ui/CNumberRuntime.hpp"
#include "ui/GageConstructor.cpp"
#include "ui/DesignObjects.hpp"
#include "ui/DesignGageConstructor.cpp"
#include "ui/DesignNumberConstructor.cpp"
#include <stdlib.h>
#include <string.h>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);

#pragma float_control(except, off, push)

namespace th105 {

static void __stdcall initialize_design_gage(CGage *gage,
    int mode, DesignTextureHandle handle, int width, int height)
{
    gage->texture_width_78 = static_cast<float>(width);
    gage->fill_mode_9c = mode;
    gage->texture_height_7c = static_cast<float>(height);
    gage->pivot_x_80 = 0;
    gage->pivot_y_84 = 0;
    gage->value_04 = handle;
    unsigned int texture_width, texture_height;
    g_title_resource_manager.get_texture_size(handle, &texture_width, &texture_height);
    gage->u_span_94 = static_cast<float>(width) / texture_width;
    gage->v_span_98 = static_cast<float>(height) / texture_height;
    float left = 0.0f / texture_width;
    gage->vertices_08[0].u = left;
    float top = 0.0f / texture_height;
    gage->vertices_08[0].v = top;
    float right = static_cast<float>(width) / texture_width;
    gage->vertices_08[1].u = right;
    gage->vertices_08[1].v = top;
    gage->vertices_08[2].u = left;
    float bottom = static_cast<float>(height) / texture_height;
    gage->vertices_08[2].v = bottom;
    gage->vertices_08[3].v = bottom;
    gage->vertices_08[3].u = right;
    gage->vertices_08[0].color = gage->vertices_08[1].color =
        gage->vertices_08[2].color = gage->vertices_08[3].color = ~0u;
    gage->vertices_08[0].z = gage->vertices_08[1].z =
        gage->vertices_08[2].z = gage->vertices_08[3].z = 0.5f;
    gage->vertices_08[0].rhw = gage->vertices_08[1].rhw =
        gage->vertices_08[2].rhw = gage->vertices_08[3].rhw = 1;
    gage->scale_x_88 = gage->scale_y_8c = 1;
    gage->angle_90 = 0;
}

} // namespace th105

#include "CNumberInitialize.cpp"

namespace th105 {

// Both coordinate reads reuse the record's integer scratch word.
static inline void read_design_position(CFileReader &reader,
    CDesignObjectBase &object, int &coordinate)
{
    reader.read(&coordinate, 4);
    object.x_0c = static_cast<float>(coordinate);
    reader.read(&coordinate, 4);
    object.y_10 = static_cast<float>(coordinate);
}

#if !_HAS_ITERATOR_DEBUGGING
typedef std::vector<DesignTextureHandle> DesignGaugeHandles;
struct DesignGaugeHandleAccess : DesignGaugeHandles {
    static __forceinline DesignTextureHandle *const &begin_storage(const DesignGaugeHandles &handles)
    {
        DesignTextureHandle *DesignGaugeHandles::*const field = &DesignGaugeHandleAccess::_Myfirst;
        return handles.*field;
    }
};
#endif

static __forceinline void read_design_gage_flip(CFileReader &reader,
    CDesignGage &object, unsigned int &flags)
{
    reader.read(&flags, 4);
    if (flags & 1) {
        object.gage_18.scale_x_88 = -1;
        object.gage_18.scale_y_8c = 1;
    }
}

static __forceinline void publish_design_entry(
    std::map<unsigned int, CDesignObjectBase *> &tree, unsigned int id,
    CDesignObjectBase *entry)
{
    if (id != 0) {
        tree.insert(std::make_pair(id, entry));
        entry->enabled_14 = false;
    }
}

} // namespace th105

void CDesignBase::load(const char *path)
{
    using namespace th105;
    FileReaderOwner file;
    file.open(path);
    char filename[260];
    char directory[260];
    char texture_path[260];
    unsigned int signature;
    _splitpath_s(path, 0, 0, directory, 260, 0, 0, filename, 256);
    CFileReader *reader = file.reader;
    unsigned int section_count;
    reader->read(&signature, 4);
    reader->read(&section_count, 4);
    std::vector<DesignTextureRectangle> rectangles(section_count);
    texture_handles_04.assign(section_count, 0);
    for (unsigned int index = 0; index < section_count; ++index) {
        memset(filename, 0, sizeof(filename));
        unsigned int filename_size;
        reader->read(&filename_size, 4);
        reader->read(filename, filename_size);
        ::wsprintfA(texture_path, "%s%s", directory, filename);
        unsigned int handle;
        g_title_resource_manager.load_texture(&handle, texture_path, 0, 0);
        texture_handles_04.at(index) = handle;
        reader->read(&rectangles.at(index).x, 4);
        reader->read(&rectangles.at(index).y, 4);
        reader->read(&rectangles.at(index).width, 4);
        reader->read(&rectangles.at(index).height, 4);
    }
    int coordinate;
    reader->read(&section_count, 4);
    unsigned int index = 0;
    if (index < section_count) do {
        unsigned int object_id;
        signed char kind;
        reader->read(&object_id, 4);
        reader->read(&kind, 1);
        struct ObjectInputs {
            unsigned int texture;
            int width, spacing, integer_digits, columns, fractional_digits;
            unsigned int sprite_flags, gauge_flags;
            int height;
        } input;
        switch (kind) {
        case 0: {
            CDesignSprite *object = new CDesignSprite;
            unsigned int texture;
            reader->read(&texture, 4);
            CSprite &sprite = object->sprite_18;
            const DesignTextureRectangle &rectangle = rectangles[texture];
            sprite.set_texture_options(texture_handles_04[texture], rectangle.x, rectangle.y,
                rectangle.width, rectangle.height, -rectangle.x, -rectangle.y);
            read_design_position(*reader, *object, coordinate);
            reader->read(&input.sprite_flags, 4);
            if (input.sprite_flags & 1) {
                object->sprite_18.scale_x_88 = -1;
                object->sprite_18.scale_y_8c = 1;
            }
            CDesignObjectBase *const entry = object;
            if (object_id != 0) {
                object_tree_20.insert(std::make_pair(object_id, entry));
                object->enabled_14 = false;
            }
            objects_14.push_back(entry);
            break;
        }
        case 1: {
            CDesignObjectBase *object = new CDesignObjectBase;
            read_design_position(*reader, *object, coordinate);
            CDesignObjectBase *const entry = object;
            publish_design_entry(object_tree_20, object_id, entry);
            objects_14.push_back(entry);
            break;
        }
        case 2: case 3: case 4: case 5: {
            CDesignGage *object = new CDesignGage;
            unsigned int texture;
            reader->read(&texture, 4);
            const DesignTextureRectangle &rectangle = rectangles[texture];
#if !_HAS_ITERATOR_DEBUGGING
            const DesignGaugeHandles &handles = texture_handles_04;
            const unsigned int slot = texture;
            // Check the index before reading the dimensions; fetch the handle at the call.
            _SCL_SECURE_VALIDATE_RANGE(slot < handles.size());
#else
            const DesignTextureHandle &handle = texture_handles_04[texture];
#endif
            const int height = rectangle.height;
            int mode = kind;
            CGage *const gauge = &object->gage_18;
            mode -= 2;
#if !_HAS_ITERATOR_DEBUGGING
            initialize_design_gage(gauge, mode,
                DesignGaugeHandleAccess::begin_storage(handles)[slot], rectangle.width, height);
#else
            initialize_design_gage(gauge, mode, handle, rectangle.width, height);
#endif
            read_design_position(*reader, *object, coordinate);
            read_design_gage_flip(*reader, *object, input.gauge_flags);
            CDesignObjectBase *const entry = object;
            if (object_id != 0) {
                object_tree_20.insert(std::make_pair(object_id, entry));
                object->enabled_14 = false;
            }
            objects_14.push_back(entry);
            break;
        }
        case 6: {
            CDesignNumber *object = new CDesignNumber;
            reader->read(&input.texture, 4);
            // The original validates this index even though number dimensions
            // are supplied separately, rather than using the rectangle value.
            static_cast<void>(rectangles[input.texture]);
            read_design_position(*reader, *object, coordinate);
            reader->read(&input.width, 4);
            reader->read(&input.height, 4);
            reader->read(&input.columns, 4);
            reader->read(&input.spacing, 4);
            reader->read(&input.integer_digits, 4);
            reader->read(&input.fractional_digits, 4);
            object->number_18.initialize(texture_handles_04[input.texture], 0, 0,
                input.width, input.height, input.columns, static_cast<float>(input.spacing),
                input.integer_digits, input.fractional_digits, 0);
            CDesignObjectBase *const entry = object;
            publish_design_entry(object_tree_20, object_id, entry);
            objects_14.push_back(entry);
            break;
        }
        default:
            break;
        }
    } while (++index < section_count);
    current_2c = objects_14.begin();
}

namespace th105 {

typedef char LoaderObjectSize[sizeof(CDesignObjectBase) == 0x18 ? 1 : -1];
typedef char LoaderSpriteSize[sizeof(CSprite) == 0x94 ? 1 : -1];
typedef char LoaderGageSize[sizeof(CGage) == 0xa4 ? 1 : -1];
typedef char LoaderTileSize[sizeof(CTile) == 0xa4 ? 1 : -1];
typedef char LoaderNumberSize[sizeof(CNumber) == 0xcc ? 1 : -1];
typedef char LoaderSpriteObjectSize[sizeof(CDesignSprite) == 0xac ? 1 : -1];
typedef char LoaderGageObjectSize[sizeof(CDesignGage) == 0xbc ? 1 : -1];
typedef char LoaderNumberObjectSize[sizeof(CDesignNumber) == 0xe4 ? 1 : -1];
typedef char LoaderNumberOffset[offsetof(CDesignNumber, number_18) == 0x18 ? 1 : -1];

} // namespace th105

#pragma float_control(pop)
