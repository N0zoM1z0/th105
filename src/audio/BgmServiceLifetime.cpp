#include <list>
#include <vector>

namespace th105 { struct BgmStreamRuntime; }
extern template std::vector<th105::BgmStreamRuntime *>::reference
    std::vector<th105::BgmStreamRuntime *>::at(std::size_t);
extern template std::list<unsigned>::iterator
    std::list<unsigned>::erase(std::list<unsigned>::iterator);

#include "audio/BgmStreamAllocationLinked.cpp"
#include "platform/BattleThreadHandleRuntime.cpp"
#include "audio/BgmService.cpp"
