#pragma once

#include "battle/GameMode.hpp"
#include "config/GameConfig.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/design/Tile.hpp"
#include "input/InputManager.hpp"

#include <new>
#include <string>
#include <vector>

namespace th105 {

struct SelectString24 {
    union {
        char buffer[16];
        char *allocation;
    } storage;
    unsigned int size;
    unsigned int capacity;

    SelectString24() : size(0), capacity(15) { storage.buffer[0] = 0; }

    __declspec(nothrow) ~SelectString24()
    {
        if (capacity >= 16)
            operator delete(storage.allocation);
        capacity = 15;
        size = 0;
        storage.buffer[0] = 0;
    }
};

struct SelectIntVector16;

struct SelectIntVectorIterator {
    SelectIntVector16 *owner;
    int *current;
};

typedef char SelectIntVectorIterator_size_must_be_0x08[
    sizeof(SelectIntVectorIterator) == 0x08 ? 1 : -1];

struct SelectIntVector16 {
    unsigned int allocator_state;
    int *begin;
    int *end;
    int *capacity;

    SelectIntVector16() : begin(0), end(0), capacity(0) {}

    SelectIntVectorIterator erase(
        SelectIntVectorIterator first, SelectIntVectorIterator last);

    __forceinline void clear()
    {
        int *last_position = end;
        if (begin > last_position)
            _invalid_parameter_noinfo();

        int *first_position = begin;
        if (first_position > end)
            _invalid_parameter_noinfo();

        SelectIntVectorIterator first = {this, first_position};
        SelectIntVectorIterator last = {this, last_position};
        erase(first, last);
    }
    void append(const int &value);

    __forceinline int size() const
    {
        return begin == 0 ? 0 : end - begin;
    }

    __declspec(nothrow) ~SelectIntVector16()
    {
        if (begin)
            operator delete(begin);
        begin = 0;
        end = 0;
        capacity = 0;
    }
};

class CSelectScenario : public CSceneBase {
public:
    CSelectScenario();
    virtual ~CSelectScenario();
    virtual int update();
    virtual bool render();
    virtual void unknown_scene_method();
    virtual void on_scene_enter(int previous_scene);
    virtual void on_scene_exit(int next_scene);
    virtual int update_selection();

    void apply_scenario(int scenario_id);

private:
    MatchSetup *match_setup;
    CInputManager *input_0c;
    std::string scenario_name;
    std::vector<int> scenario_ids;
    int scenario_count;
    DesignTextureHandle texture_40;
    CSprite color_44;
    DesignTextureHandle texture_d8;
    CSprite color_dc;
    DesignTextureHandle texture_170;
    CTile color_174;
    DesignTextureHandle texture_218;
    CSprite color_21c;
    UiDesignObject *selection_data;
    UiDesignObject *scenario_data;
    CSprite *preview_data;
    MenuCursorState player_cursor;
    MenuCursorState scenario_cursor;
    TitleDesignResource design_2e4;
    UiDesignObject *design_500[3];
    UiDesignObject *design_100;
    UiDesignObject *design_600[4];
    unsigned int timer_338;
    float transition;
    float preview_alpha;
    GuideOverlay guide;
};


typedef char CSelectScenario_size_must_be_0x3ec[
    sizeof(CSelectScenario) == 0x3EC ? 1 : -1];

} // namespace th105
