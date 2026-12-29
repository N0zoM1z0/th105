#pragma once

// VC8 vector growth for the 80-byte DirectInput state.
#include "input/InputManager.hpp"

typedef std::vector<th105::RawGamepadState> RawGamepadStates;

extern template unsigned int RawGamepadStates::size() const;
extern template void RawGamepadStates::_Xlen();

template <>
template <>
__declspec(noinline) th105::RawGamepadState *
RawGamepadStates::_Umove<th105::RawGamepadState *>(th105::RawGamepadState *first,
                                                   th105::RawGamepadState *last,
                                                   th105::RawGamepadState *destination)
{
    return stdext::_Unchecked_uninitialized_move(first, last, destination, this->_Alval);
}

template <>
void RawGamepadStates::_Insert_n(iterator where, size_type count, const value_type &value)
{
#if _HAS_ITERATOR_DEBUGGING
    if (where._Mycont != this || where._Myptr < _Myfirst || _Mylast < where._Myptr)
        _DEBUG_ERROR("vector insert iterator outside range");
#endif

    value_type copy = value;
    size_type room = capacity();
    if (count == 0) {
        // No change to storage.
    } else if (max_size() - (_Myfirst == 0 ? 0 : static_cast<size_type>(_Mylast - _Myfirst)) <
               count) {
        _Xlen();
        __assume(0); // The separately compiled SDK member always throws length_error.
    } else if (room < (_Myfirst == 0 ? 0 : static_cast<size_type>(_Mylast - _Myfirst)) + count) {
        room = max_size() - room / 2 < room ? 0 : room + room / 2;
        if (room < (_Myfirst == 0 ? 0 : static_cast<size_type>(_Mylast - _Myfirst)) + count)
            room = size() + count;

        pointer allocation = this->_Alval.allocate(room);
        pointer next = allocation;
        try {
            // The old allocation is only a source of copies on this path.
            next = _Umove<const value_type *>(_Myfirst, _VEC_ITER_BASE(where), allocation);
            next = _Ufill(next, count, copy);
            _Umove<const value_type *>(_VEC_ITER_BASE(where), _Mylast, next);
        } catch (...) {
            _Destroy(allocation, next);
            this->_Alval.deallocate(allocation, room);
            throw;
        }

        count += (_Myfirst == 0 ? 0 : static_cast<size_type>(_Mylast - _Myfirst));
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
        std::_Copy_backward_opt(_VEC_ITER_BASE(where), old_end - count, old_end,
                                std::_Iter_random(_VEC_ITER_BASE(where), old_end),
                                std::_Ptr_cat(_VEC_ITER_BASE(where), old_end),
                                std::_Range_checked_iterator_tag());
        fill(_VEC_ITER_BASE(where), _VEC_ITER_BASE(where) + count, copy);
    }
}
