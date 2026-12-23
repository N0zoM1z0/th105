#include <list>
#include <vector>

namespace th105 {
struct BgmStream;
}
extern template std::vector<th105::BgmStream *>::reference
    std::vector<th105::BgmStream *>::at(std::size_t);
extern template std::list<unsigned>::iterator
    std::list<unsigned>::erase(std::list<unsigned>::iterator);

#include "audio/BgmStreamAllocationLinked.cpp"
#include "platform/BattleThreadHandle.cpp"
#include "audio/BgmService.cpp"
