#pragma once

#include "DesignBaseLifetime.hpp"
#include "Menu.hpp"

namespace th105 {

class CMenuContinue : public Menu {
public:
    explicit CMenuContinue(void *owner);
    virtual ~CMenuContinue();
    virtual bool update();
    virtual void render();

private:
    unsigned char state_04;
    CDesignBase design_08;
    void *owner_3c;
};

class CMenuEnd : public Menu {
public:
    explicit CMenuEnd(void *owner);
    virtual ~CMenuEnd();
    virtual bool update();
    virtual void render();

private:
    void initialize_runtime_4404f0();
    void hide_profile_message_43f8d0();

    unsigned char state_04;
    CDesignBase design_08;
    void *owner_3c;
    unsigned char reserved_40[4];
};

typedef char MenuContinueSize[sizeof(CMenuContinue) == 0x40 ? 1 : -1];
typedef char MenuEndSize[sizeof(CMenuEnd) == 0x44 ? 1 : -1];

} // namespace th105
