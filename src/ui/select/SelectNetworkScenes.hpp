#pragma once

#include "ui/select/SelectConstructor.hpp"

namespace th105 {

class CSelectSV : public CSelect {
public:
    CSelectSV();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);

    unsigned char pending;
};

class CSelectCL : public CSelect {
public:
    CSelectCL();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);

    unsigned char pending;
};

typedef char CSelectSVExtent[sizeof(CSelectSV) == 0x2edc ? 1 : -1];
typedef char CSelectCLExtent[sizeof(CSelectCL) == 0x2edc ? 1 : -1];
typedef char CSelectSVPendingOffset[offsetof(CSelectSV, pending) == 0x2ed8 ? 1 : -1];
typedef char CSelectCLPendingOffset[offsetof(CSelectCL, pending) == 0x2ed8 ? 1 : -1];

} // namespace th105
