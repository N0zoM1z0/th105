#include "AudioSchedulerRuntime.hpp"

template __forceinline std::list<void *>::iterator
std::list<void *>::erase(std::list<void *>::iterator);

namespace th105 {

ListenerHandles::iterator __stdcall ListenerHandles::erase_handle(iterator where)
{
    return std::list<void *>::erase(where);
}

} // namespace th105
