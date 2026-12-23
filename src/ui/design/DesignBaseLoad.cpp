// Loads a binary design and initializes its gauges.
#define TH105_FILE_READER_OWNER_DTOR_VISIBLE
#include "DesignBaseLifetime.hpp"
#include "DesignTextureRectangle.hpp"
#include "assets/FileReader.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/Tile.hpp"
#include "ui/design/CNumber.hpp"
#include "ui/design/GageConstructor.cpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/DesignGageConstructor.cpp"
#include "ui/design/DesignNumberConstructor.cpp"
#include <stdlib.h>
#include <string.h>

#pragma float_control(except, off, push)

namespace th105 {

// Object kinds in a design file. The four gauge kinds give the fill mode.
enum DesignObjectKind {
    DesignObjectSprite = 0,
    DesignObjectAnchor = 1,
    DesignObjectGaugeFirst = 2,
    DesignObjectGaugeSecond = 3,
    DesignObjectGaugeThird = 4,
    DesignObjectGaugeFourth = 5,
    DesignObjectNumber = 6,
};

static void __stdcall initialize_design_gage(CGage *gage, int mode, DesignTextureHandle handle,
                                             int width, int height)
{
    gage->texture_width = width;
    gage->fill_mode = mode;
    gage->texture_height = height;
    gage->pivot_x = 0;
    gage->pivot_y = 0;
    gage->texture_handle = handle;
    unsigned int texture_width, texture_height;
    g_title_resource_manager.get_texture_size(handle, &texture_width, &texture_height);
    gage->u_span = static_cast<float>(width) / texture_width;
    gage->v_span = static_cast<float>(height) / texture_height;
    float left = 0.0f / texture_width;
    gage->vertices[0].u = left;
    float top = 0.0f / texture_height;
    gage->vertices[0].v = top;
    float right = static_cast<float>(width) / texture_width;
    gage->vertices[1].u = right;
    gage->vertices[1].v = top;
    gage->vertices[2].u = left;
    float bottom = static_cast<float>(height) / texture_height;
    gage->vertices[2].v = bottom;
    gage->vertices[3].v = bottom;
    gage->vertices[3].u = right;
    gage->vertices[0].color = gage->vertices[1].color = gage->vertices[2].color =
        gage->vertices[3].color = ~0u;
    gage->vertices[0].z = gage->vertices[1].z = gage->vertices[2].z = gage->vertices[3].z = 0.5f;
    gage->vertices[0].rhw = gage->vertices[1].rhw = gage->vertices[2].rhw = gage->vertices[3].rhw =
        1;
    gage->scale_x = gage->scale_y = 1;
    gage->angle = 0;
}

} // namespace th105

#include "CNumberInitialize.cpp"
#include <windows.h>

namespace th105 {

// Both coordinate reads reuse the record's integer scratch word.
static inline void read_design_position(CFileReader &reader, CDesignObjectBase &object,
                                        int &coordinate)
{
    reader.read(&coordinate, 4);
    object.position_x = coordinate;
    reader.read(&coordinate, 4);
    object.position_y = coordinate;
}

#if !_HAS_ITERATOR_DEBUGGING
typedef std::vector<DesignTextureHandle> DesignGaugeHandles;
struct DesignGaugeHandleAccess : DesignGaugeHandles {
    static __forceinline DesignTextureHandle *const &
    begin_storage(const DesignGaugeHandles &handles)
    {
        DesignTextureHandle *DesignGaugeHandles::*const field = &DesignGaugeHandleAccess::_Myfirst;
        return handles.*field;
    }
};
#endif

static __forceinline void read_design_gage_flip(CFileReader &reader, CDesignGage &object,
                                                unsigned int &flags)
{
    reader.read(&flags, 4);
    if (flags & 1) {
        object.gauge.scale_x = -1;
        object.gauge.scale_y = 1;
    }
}

static __forceinline void publish_design_entry(std::map<unsigned int, CDesignObjectBase *> &tree,
                                               unsigned int id, CDesignObjectBase *entry)
{
    if (id != 0) {
        tree.insert(std::make_pair(id, entry));
        entry->enabled = false;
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
    texture_handles.assign(section_count, 0);
    for (unsigned int index = 0; index < section_count; ++index) {
        memset(filename, 0, sizeof(filename));
        unsigned int filename_size;
        reader->read(&filename_size, 4);
        reader->read(filename, filename_size);
        ::wsprintfA(texture_path, "%s%s", directory, filename);
        unsigned int handle = g_title_resource_manager.load_texture(texture_path, 0, 0);
        texture_handles.at(index) = handle;
        reader->read(&rectangles.at(index).x, 4);
        reader->read(&rectangles.at(index).y, 4);
        reader->read(&rectangles.at(index).width, 4);
        reader->read(&rectangles.at(index).height, 4);
    }
    int coordinate;
    reader->read(&section_count, 4);
    unsigned int index = 0;
    if (index < section_count)
        do {
            unsigned int object_id;
            signed char kind;
            reader->read(&object_id, 4);
            reader->read(&kind, 1);
            unsigned int input_texture;
            int input_width, input_spacing, input_integer_digits, input_columns,
                input_fractional_digits;
            unsigned int input_sprite_flags, input_gauge_flags;
            int input_height;
            switch (kind) {
            case DesignObjectSprite: {
                CDesignSprite *object = new CDesignSprite;
                unsigned int texture;
                reader->read(&texture, 4);
                CSprite &sprite = object->sprite;
                const DesignTextureRectangle &rectangle = rectangles[texture];
                sprite.set_texture_options(texture_handles[texture], rectangle.x, rectangle.y,
                                           rectangle.width, rectangle.height, -rectangle.x,
                                           -rectangle.y);
                read_design_position(*reader, *object, coordinate);
                reader->read(&input_sprite_flags, 4);
                if (input_sprite_flags & 1) {
                    object->sprite.scale_x = -1;
                    object->sprite.scale_y = 1;
                }
                CDesignObjectBase *const entry = object;
                if (object_id != 0) {
                    objects_by_id.insert(std::make_pair(object_id, entry));
                    object->enabled = false;
                }
                draw_order.push_back(entry);
                break;
            }
            case DesignObjectAnchor: {
                CDesignObjectBase *object = new CDesignObjectBase;
                read_design_position(*reader, *object, coordinate);
                CDesignObjectBase *const entry = object;
                publish_design_entry(objects_by_id, object_id, entry);
                draw_order.push_back(entry);
                break;
            }
            case DesignObjectGaugeFirst:
            case DesignObjectGaugeSecond:
            case DesignObjectGaugeThird:
            case DesignObjectGaugeFourth: {
                CDesignGage *object = new CDesignGage;
                unsigned int texture;
                reader->read(&texture, 4);
                const DesignTextureRectangle &rectangle = rectangles[texture];
#if !_HAS_ITERATOR_DEBUGGING
                const DesignGaugeHandles &handles = texture_handles;
                const unsigned int slot = texture;
                // Check the index before reading the dimensions; fetch the handle at the call.
                _SCL_SECURE_VALIDATE_RANGE(slot < handles.size());
#else
                const DesignTextureHandle &handle = texture_handles[texture];
#endif
                const int height = rectangle.height;
                int mode = kind;
                CGage *const gauge = &object->gauge;
                mode -= DesignObjectGaugeFirst;
#if !_HAS_ITERATOR_DEBUGGING
                initialize_design_gage(gauge, mode,
                                       DesignGaugeHandleAccess::begin_storage(handles)[slot],
                                       rectangle.width, height);
#else
                initialize_design_gage(gauge, mode, handle, rectangle.width, height);
#endif
                read_design_position(*reader, *object, coordinate);
                read_design_gage_flip(*reader, *object, input_gauge_flags);
                CDesignObjectBase *const entry = object;
                if (object_id != 0) {
                    objects_by_id.insert(std::make_pair(object_id, entry));
                    object->enabled = false;
                }
                draw_order.push_back(entry);
                break;
            }
            case DesignObjectNumber: {
                CDesignNumber *object = new CDesignNumber;
                reader->read(&input_texture, 4);
                // The original validates this index even though number dimensions
                // are supplied separately, rather than using the rectangle value.
                rectangles[input_texture];
                read_design_position(*reader, *object, coordinate);
                reader->read(&input_width, 4);
                reader->read(&input_height, 4);
                reader->read(&input_columns, 4);
                reader->read(&input_spacing, 4);
                reader->read(&input_integer_digits, 4);
                reader->read(&input_fractional_digits, 4);
                object->number.initialize(texture_handles[input_texture], 0, 0, input_width,
                                          input_height, input_columns, input_spacing,
                                          input_integer_digits, input_fractional_digits, 0);
                CDesignObjectBase *const entry = object;
                publish_design_entry(objects_by_id, object_id, entry);
                draw_order.push_back(entry);
                break;
            }
            default:
                break;
            }
        } while (++index < section_count);
    draw_cursor = draw_order.begin();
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
typedef char LoaderNumberOffset[offsetof(CDesignNumber, number) == 0x18 ? 1 : -1];

} // namespace th105

#pragma float_control(pop)
