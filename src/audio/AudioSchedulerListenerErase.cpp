#include "AudioSchedulerRuntime.hpp"

template __forceinline std::list<void *>::iterator
std::list<void *>::erase(std::list<void *>::iterator);

namespace th105 {

ListenerHandles::iterator __stdcall ListenerHandles::erase_handle(iterator where)
{
#if _HAS_ITERATOR_DEBUGGING
    return std::list<void *>::erase(where);
#else
    // Bind the receiver's sentinel before the checked increment, which
    // validates against the iterator's own container.
    const _Nodeptr &head = _Myhead;
    _Nodeptr node = (where++)._Mynode();
    if (node != head) {
        _Nextnode(_Prevnode(node)) = _Nextnode(node);
        _Prevnode(_Nextnode(node)) = _Prevnode(node);
        this->_Alnod.destroy(node);
        this->_Alnod.deallocate(node, 1);
        --_Mysize;
    }
    return where;
#endif
}

} // namespace th105
