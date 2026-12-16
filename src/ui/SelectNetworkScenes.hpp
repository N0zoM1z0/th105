#pragma once

#include "ui/SelectConstructor.hpp"

namespace th105 {

class CSelectSV : public CSelect {
public:
    CSelectSV();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);

    unsigned char pending_2ed8;
};

class CSelectCL : public CSelect {
public:
    CSelectCL();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);

    unsigned char pending_2ed8;
};

typedef char CSelectSVExtent[sizeof(CSelectSV) == 0x2edc ? 1 : -1];
typedef char CSelectCLExtent[sizeof(CSelectCL) == 0x2edc ? 1 : -1];
typedef char CSelectSVPendingOffset[offsetof(CSelectSV, pending_2ed8) == 0x2ed8 ? 1 : -1];
typedef char CSelectCLPendingOffset[offsetof(CSelectCL, pending_2ed8) == 0x2ed8 ? 1 : -1];

} // namespace th105
