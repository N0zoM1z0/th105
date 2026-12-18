#pragma once

#include "characters/RosterObjectBase.hpp"

// The fifteen fighters' object classes.
#include "characters/reimu/ReimuObject.hpp"
#include "characters/marisa/MarisaObject.hpp"
#include "characters/sakuya/SakuyaObject.hpp"
#include "characters/alice/AliceObject.hpp"
#include "characters/patchouli/PatchouliObject.hpp"
#include "characters/youmu/YoumuObject.hpp"
#include "characters/remilia/RemiliaObject.hpp"
#include "characters/yuyuko/YuyukoObject.hpp"
#include "characters/yukari/YukariObject.hpp"
#include "characters/suika/SuikaObject.hpp"
#include "characters/udonge/UdongeObject.hpp"
#include "characters/komachi/KomachiObject.hpp"
#include "characters/aya/AyaObject.hpp"
#include "characters/iku/IkuObject.hpp"
#include "characters/tenshi/TenshiObject.hpp"

typedef char RosterObjectParentOffset[offsetof(ReimuObject, parent_object) == 0x34c ? 1 : -1];
typedef char RosterObjectChildrenOffset[offsetof(ReimuObject, child_objects) == 0x350 ? 1 : -1];
