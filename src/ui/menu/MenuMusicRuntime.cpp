#include "input/InputButtonIndex.hpp"
#include "MenuMusic.hpp"
#include "ui/design/DesignObjects.hpp"

#include "ui/profile/ProfileMenu.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "audio/BgmPlayback.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "config/ScoreData.hpp"
#include "input/MenuInputRuntime.hpp"
#include "input/DirectInputScanCodes.hpp"

extern "C" const char menu_music_design_path[] = "data/menu/musicroom/musicroom.dat";
extern "C" const char title_bgm_path[];

namespace th105 {


CMenuMusic::CMenuMusic()
{
    design.load(menu_music_design_path);
    design.bind_object_alt(&row_anchor, 100);
    row_anchor->enabled = true;
    guide.load(21);
    guide.visible = true;
    music_list.populate();

    if (music_list.item_count() != 0) {
        CInputManager *input = g_active_menu_input;
        if (input != 0)
            cursors[0].input_counter = &input->hold.horizontal;
        else
            cursors[0].input_counter = 0;
        cursors[0].selection = 0;
        cursors[0].window_start = 0;
        cursors[0].item_count = 2;
        cursors[0].page_size = 0;

        if (input != 0)
            cursors[1].input_counter = &input->hold.vertical;
        else
            cursors[1].input_counter = 0;
        cursors[1].selection = 0;
        cursors[1].window_start = 0;
        cursors[1].item_count = 16;
        cursors[1].page_size = 0;
    }
}

CMenuMusic::~CMenuMusic()
{
    music_list.shutdown();
    design.virtual_cleanup();
}

bool CMenuMusic::update_primary()
{
    HoldCounters *input = &g_active_menu_input->hold;
    MenuCursorState *cursor = cursors;
    unsigned char row_change =
        static_cast<unsigned char>(cursor[1].update());
    row_change += row_change;
    const int zero = 0;
    if (static_cast<unsigned char>(cursor[0].update()) | row_change) {
        if (cursors[1].selection == 15)
            cursors[0].selection = zero;
        dispatch_indexed_event(SystemSoundCursor);
    }

    if (input->buttons[InputButtonA] == 1) {
        unsigned index = static_cast<unsigned>(
            cursors[1].selection + 16 * cursors[0].selection);
        const std::string &path = music_list.paths[index];
        if (get_score_data()->contains_bgm_path(path.c_str()))
            play_bgm(music_list.paths[index].c_str());
    } else if (input->buttons[InputButtonC] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        install_menu_object(new CProfileMenu());
    } else if (input->buttons[InputButtonB] == 1 ||
               is_menu_initial_press(ScanEscape, false, false, false)) {
        dispatch_indexed_event(SystemSoundCancel);
        play_bgm(title_bgm_path);
        return false;
    }
    return true;
}

bool CMenuMusic::update()
{
    guide.update();
    if (music_list.item_count() == 0)
        return false;
    return update_primary();
}

void CMenuMusic::render()
{
    if (music_list.item_count() == 0)
        return;

    const float left_x = static_cast<float>(
        static_cast<double>(row_anchor->position_x) + 4.0);
    const float top_y = row_anchor->position_y;
    const float cursor_x = static_cast<float>(
        static_cast<double>(cursors[0].selection) * 256.0 +
        static_cast<double>(row_anchor->position_x));
    const float cursor_y = static_cast<float>(
        static_cast<double>(cursors[1].selection) * 16.0 +
        static_cast<double>(row_anchor->position_y));
    render_cursor(cursor_x, cursor_y, 256.0f);

    const float right_x = static_cast<float>(
        static_cast<double>(left_x) + 256.0);
    for (unsigned int row = 0; row < 16; ++row) {
        const float y = static_cast<float>(
            static_cast<float>(row) * 16.0 +
            static_cast<double>(top_y));
        music_list.render_item(left_x, y, row);
        music_list.render_item(right_x, y, row + 16);
    }

    design.render();
    guide.render();
}

} // namespace th105
