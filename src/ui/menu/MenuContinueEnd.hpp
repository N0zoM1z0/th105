#pragma once

#include "ui/design/DesignBaseLifetime.hpp"
#include "Menu.hpp"

namespace th105 {

struct CBattleManagerBase;
struct CBattleManagerStory;

class CMenuContinue : public Menu {
public:
    explicit CMenuContinue(CBattleManagerStory *owner);
    virtual ~CMenuContinue();
    virtual bool update();
    virtual void render();

private:
    enum State {
        SHOW_REPLAY_PROMPT = 0,
        WAIT_REPLAY_CHOICE = 1,
        WAIT_REPLAY_NOTICE = 2,
        SHOW_CONTINUE_PROMPT = 10,
        WAIT_CONTINUE_CHOICE = 11,
        START_CONTINUE_FADE = 12,
        WAIT_CONTINUE_FADE = 13
    };

    unsigned char state;
    CDesignBase design;
    CBattleManagerStory *story_owner;
};

class CMenuEnd : public Menu {
public:
    explicit CMenuEnd(CBattleManagerBase *owner);
    virtual ~CMenuEnd();
    virtual bool update();
    virtual void render();

private:
    void initialize_runtime();

    enum State {
        WAIT_DISMISSAL = 0,
        SHOW_REPLAY_PROMPT = 1,
        WAIT_REPLAY_CHOICE = 2,
        WAIT_REPLAY_NOTICE = 3
    };

    unsigned char state;
    CDesignBase design;
    CBattleManagerBase *battle_owner;
    unsigned char unused_tail[4];
};

typedef char MenuContinueSize[sizeof(CMenuContinue) == 0x40 ? 1 : -1];
typedef char MenuEndSize[sizeof(CMenuEnd) == 0x44 ? 1 : -1];

} // namespace th105
