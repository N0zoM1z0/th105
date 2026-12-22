#pragma once

#include "ui/replay/FileList.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "ui/design/DesignBaseLifetime.hpp"

#include <deque>
#include <string>

namespace th105 {

class MusicList : public CFileList {
public:
    MusicList();
    virtual void populate();

private:
    friend class CMenuMusic;
    std::deque<std::string> paths;
    std::deque<std::string> titles;
};

class CMenuMusic : public Menu {
public:
    CMenuMusic();
    virtual ~CMenuMusic();
    virtual bool update();
    virtual void render();

private:
    bool update_primary();

    MusicList music_list;
    CDesignBase design;
    ::CDesignObjectBase *row_anchor;
    unsigned int unused_after_row_anchor;
    MenuCursorState cursors[2];
    GuideOverlay guide;
};

typedef char MusicList_size_must_be_0xdc[
    sizeof(MusicList) == 0xdc ? 1 : -1];
typedef char CMenuMusic_size_must_be_0x1ec[
    sizeof(CMenuMusic) == 0x1ec ? 1 : -1];

} // namespace th105
