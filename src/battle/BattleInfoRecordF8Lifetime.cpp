#include "InfoManagerResources.hpp"

namespace th105 {

BattleInfoRecordF8::BattleInfoRecordF8()
{
    owned_effect[0] = 0;
    owned_effect[1] = 0;
    owned_effect[2] = 0;
    owned_effect[3] = 0;
    owned_effect[4] = 0;
}

static __forceinline void release_effect(void *&effect)
{
    if (effect != 0) {
        --*reinterpret_cast<int *>(static_cast<unsigned char *>(effect) + 0x158);
        effect = 0;
    }
}

BattleInfoRecordF8::~BattleInfoRecordF8()
{
    release_effect(owned_effect[0]);
    release_effect(owned_effect[1]);
    release_effect(owned_effect[2]);
    release_effect(owned_effect[3]);
    release_effect(owned_effect[4]);
}

} // namespace th105
