#pragma once

// VC8 checked vector growth of the 32-byte UDP initialization records.
// Reallocation copies from the old buffer.
#include "network/transport/NetworkWinsockTrees.hpp"
#include <vector>

typedef std::vector<th105::NetworkPeerRecord> InitializePeers;

template <>
template <>
__declspec(noinline) th105::NetworkPeerRecord *
InitializePeers::_Umove<th105::NetworkPeerRecord *>(th105::NetworkPeerRecord *first,
                                                    th105::NetworkPeerRecord *last,
                                                    th105::NetworkPeerRecord *destination)
{
    return stdext::_Unchecked_uninitialized_move(first, last, destination, this->_Alval);
}

template <>
void InitializePeers::_Insert_n(iterator where, size_type count, const value_type &value)
{
#if _HAS_ITERATOR_DEBUGGING
    if (where._Mycont != this || where._Myptr < _Myfirst || _Mylast < where._Myptr)
        _DEBUG_ERROR("vector insert iterator outside range");
#endif

    value_type copy = value;
    size_type room = capacity();
    if (count == 0) {
        // No change to storage.
    } else if (max_size() - size() < count) {
        _Xlen();
    } else if (room < size() + count) {
        room = max_size() - room / 2 < room ? 0 : room + room / 2;
        if (room < size() + count)
            room = size() + count;
        pointer allocation = this->_Alval.allocate(room);
        pointer next = allocation;
        try {
            next = _Umove<const value_type *>(_Myfirst, _VEC_ITER_BASE(where), allocation);
            next = _Ufill(next, count, copy);
            _Umove<const value_type *>(_VEC_ITER_BASE(where), _Mylast, next);
        } catch (...) {
            _Destroy(allocation, next);
            this->_Alval.deallocate(allocation, room);
            throw;
        }
        count += size();
        if (_Myfirst != 0) {
            _Destroy(_Myfirst, _Mylast);
            this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
        }
#if _HAS_ITERATOR_DEBUGGING
        this->_Orphan_all();
#endif
        _Myend = allocation + room;
        _Mylast = allocation + count;
        _Myfirst = allocation;
    } else if (static_cast<size_type>(_Mylast - _VEC_ITER_BASE(where)) < count) {
        _Umove(_VEC_ITER_BASE(where), _Mylast, _VEC_ITER_BASE(where) + count);
        try {
            _Ufill(_Mylast, count - (_Mylast - _VEC_ITER_BASE(where)), copy);
        } catch (...) {
            _Destroy(_VEC_ITER_BASE(where) + count, _Mylast + count);
            throw;
        }
        _Mylast += count;
#if _HAS_ITERATOR_DEBUGGING
        _Orphan_range(where._Myptr, _Mylast);
#endif
        fill(_VEC_ITER_BASE(where), _Mylast - count, copy);
    } else {
        pointer old_end = _Mylast;
        _Mylast = _Umove(old_end - count, old_end, _Mylast);
#if _HAS_ITERATOR_DEBUGGING
        _Orphan_range(where._Myptr, _Mylast);
#endif
        stdext::_Unchecked_move_backward(_VEC_ITER_BASE(where), old_end - count, old_end);
        fill(_VEC_ITER_BASE(where), _VEC_ITER_BASE(where) + count, copy);
    }
}
