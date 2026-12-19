#pragma once

#include <deque>
#include <string>

#include "ui/design/GuideOverlay.hpp"
#include "ui/design/Tile.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/select/MenuSelect.hpp"
#include "PlayerSlotRecord.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

struct ProfileStringTemporary {
    unsigned int allocator_state;
    union {
        char buffer[16];
        char *allocation;
    } storage;
    unsigned int size;
    unsigned int capacity;

    ~ProfileStringTemporary();
};

struct ProfileEditor168 {
    DesignTextureHandle texture_primary;
    DesignTextureHandle texture_secondary;
    void *source;
    CTile primary_tile;
    CTile secondary_tile;
    int width;
    int x_158;
    int y_15c;
    int state_160;
    int record_limit_164;

    ProfileEditor168();
    ~ProfileEditor168();
    void initialize(void *records, int record_size);
    void shutdown();
    signed char update_selection();
    void read_profile_name(MenuString *output);
    void render(float x, float y);
};

struct ProfileNameList {
    void reset();
    int item_count();
    void render_item(float x, float y, unsigned int index);
    bool contains(const MenuString *profile) const;
    MenuString *row_at(unsigned int index);
    void trim_item_text(MenuString *value);
};

class CProfileMenu : public Menu {
public:
    CProfileMenu();
    virtual ~CProfileMenu();
    virtual bool update();
    virtual void render();

private:
    bool update_primary();
    bool update_create();
    bool update_deck_edit();
    bool update_key_config();
    bool update_copy();
    bool update_delete();
    bool update_rename();
    bool commit_create();
    bool commit_copy();
    bool commit_delete();
    signed char commit_profile_change();

    ProfileMenuBaseData base_data;
    int state_340;
    signed char substate;
    unsigned char reserved_345[3];
    TitleDesignResource design;
    ::CDesignObjectBase *label;
    ::CDesignObjectBase *items[7];
    MenuCursorState cursor;
    ProfileEditor168 editor;
    std::string string_518;
    std::string string_534;
    std::string string_550;
    std::string string_56c;
    std::string string_588;
    GuideOverlay guides[5];
};

typedef char ProfileMenuBaseData_size_must_be_0x33c[
    sizeof(ProfileMenuBaseData) == 0x33C ? 1 : -1];
typedef char ProfileEditor168_size_must_be_0x168[
    sizeof(ProfileEditor168) == 0x168 ? 1 : -1];
typedef char ProfileEditor168_source_offset_must_be_0x08[
    offsetof(ProfileEditor168, source) == 0x08 ? 1 : -1];
typedef char ProfileEditor168_width_offset_must_be_0x154[
    offsetof(ProfileEditor168, width) == 0x154 ? 1 : -1];
typedef char ProfileEditor168_limit_offset_must_be_0x164[
    offsetof(ProfileEditor168, record_limit_164) == 0x164 ? 1 : -1];
typedef char ProfileStringTemporary_size_must_be_0x1c[
    sizeof(ProfileStringTemporary) == 0x1C ? 1 : -1];
typedef char ProfileMenu_std_string_size_must_be_0x1c[
    sizeof(std::string) == 0x1C ? 1 : -1];
typedef char CProfileMenu_size_must_be_0x8ec[
    sizeof(CProfileMenu) == 0x8EC ? 1 : -1];

} // namespace th105
