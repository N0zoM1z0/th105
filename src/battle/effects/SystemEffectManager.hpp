#pragma once

#define TH105_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY
#include "characters/TObjectManagerBase.hpp"
#undef TH105_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY

#include "SystemEffectObject.hpp"

class SystemEffectObject;

namespace th105 {

// The SystemEffect manager is a TObjectManagerBase specialization of 0x60
// bytes, with its tracked objects at +0x54. Its render-each member is a
// multiple-inheritance pointer to member.
template <typename ObjectType>
class SystemEffectManager
    : public TObjectManagerBase<ObjectType, ::SystemEffectObjectBase> {
public:
    ObjectType *spawn(const char *path, short display_profile, float x, float y);
    void render_each(void (::SystemEffectObjectBase::*method)());
};

typedef char SystemEffectManager_size_must_be_0x60[
    sizeof(SystemEffectManager< ::SystemEffectObject>) == 0x60 ? 1 : -1];

} // namespace th105
