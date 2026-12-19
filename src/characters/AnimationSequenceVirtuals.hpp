#pragma once

#include <stddef.h>
#include <map>
#include "battle/animation/PatResourceContracts.hpp"

namespace th105 {

typedef PatRecord88 AnimationSequenceFrame;
typedef PatGroup AnimationSequenceBlock;

typedef std::map<int, AnimationSequenceBlock *> AnimationSequenceMap;



typedef char AnimationSequenceFrame_size_must_be_0x88[
    sizeof(AnimationSequenceFrame) == 0x88 ? 1 : -1];
typedef char AnimationSequenceBlock_size_must_be_0x20[
    sizeof(AnimationSequenceBlock) == 0x20 ? 1 : -1];


} // namespace th105
