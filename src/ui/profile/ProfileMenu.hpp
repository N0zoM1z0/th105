#pragma once

#include <deque>
#include <string>

#include "ui/design/GuideOverlay.hpp"
#include "ui/design/Tile.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "PlayerSlotRecord.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

struct ProfileEditor {
    DesignTextureHandle edit_texture;
    DesignTextureHandle composition_texture;
    TextFontOwner *font; // Borrowed; the editor owns only the rendered textures.
    CTile edit_tile;
    CTile composition_tile;
    int cell_size;
    int atlas_x;
    int atlas_y;
    int caret_blink_tick;
    int configured_byte_limit;

    ProfileEditor();
    ~ProfileEditor();
    void initialize(TextFontOwner *text_font, int byte_limit);
    void shutdown();
    signed char update_selection();
    void read_profile_name(std::string *output);
    void render(float x, float y);
};

struct ProfileNameList {
    void reset();
    int item_count();
    void render_item(float x, float y, unsigned int index);
    bool contains(const std::string *profile) const;
    std::string *row_at(unsigned int index);
    void trim_item_text(std::string *value);
};

class CProfileMenu : public Menu {
public:
    CProfileMenu();
    virtual ~CProfileMenu();
    virtual bool update();
    virtual void render();

private:
    enum Operation {
        OP_ACTION_LIST = 0,
        OP_CREATE = 1,
        OP_EDIT_DECK = 2,
        OP_CONFIGURE_KEYS = 3,
        OP_COPY = 4,
        OP_DELETE = 5,
        OP_RENAME = 6
    };
    enum ActionRow {
        ROW_EDIT_DECK = 0,
        ROW_CONFIGURE_KEYS = 1,
        ROW_CREATE = 2,
        ROW_COPY = 3,
        ROW_DELETE = 4,
        ROW_RENAME = 5,
        ROW_EXIT = 6
    };
    enum OperationPhase {
        PHASE_BEGIN = 0, // Edit a new name for Create; browse profiles for the other operations.
        PHASE_SUCCESS_NOTICE = 1,
        PHASE_FAILURE_NOTICE = 2,
        PHASE_CONFIRM = 3,
        PHASE_EDIT_RENAME = 4
    };
    enum GuideIndex {
        GUIDE_ACTION_LIST = 0,
        GUIDE_EDIT_NAME = 1,
        GUIDE_RESULT = 2,
        GUIDE_CONFIRM = 3,
        GUIDE_PROFILE_LIST = 4
    };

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

    // Child editors borrow this slot while they are on the menu stack.
    PlayerSlotRecord profile_to_edit;
    Operation operation;
    signed char phase;
    CDesignBase design;
    ::CDesignObjectBase *label;
    ::CDesignObjectBase *items[7];
    MenuCursorState cursor;
    ProfileEditor editor;
    std::string selected_filename;
    std::string selected_stem;
    std::string requested_filename;
    std::string entered_stem;
    std::string message_text;
    GuideOverlay guides[5];
};

typedef char ProfileEditor_size_must_be_0x168[sizeof(ProfileEditor) == 0x168 ? 1 : -1];
typedef char ProfileEditor_font_offset_must_be_0x08[offsetof(ProfileEditor, font) == 0x08 ? 1 : -1];
typedef char ProfileEditor_cell_geometry[offsetof(ProfileEditor, cell_size) == 0x154 &&
                                                 offsetof(ProfileEditor, atlas_x) == 0x158 &&
                                                 offsetof(ProfileEditor, atlas_y) == 0x15c
                                             ? 1
                                             : -1];
typedef char ProfileEditor_limit_offset_must_be_0x164
    [offsetof(ProfileEditor, configured_byte_limit) == 0x164 ? 1 : -1];
typedef char ProfileMenu_std_string_size_must_be_0x1c[sizeof(std::string) == 0x1C ? 1 : -1];
typedef char CProfileMenu_size_must_be_0x8ec[sizeof(CProfileMenu) == 0x8EC ? 1 : -1];

} // namespace th105
