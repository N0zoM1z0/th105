#include <vector>

extern template void std::vector<unsigned char>::_Xlen();
typedef std::vector<unsigned char> TrackedKeys;

// Both growth paths use the same placement fill. Keep the source as a
// reference and initialize the count before the destination cursor.
template <>
__declspec(noinline) unsigned char *TrackedKeys::_Ufill(pointer first, size_type count,
                                                        const value_type &value)
{
    size_type remaining = count;
    for (pointer out = first; remaining > 0; --remaining, ++out) {
        const value_type &source = value;
        *out = source;
    }
    return first + count;
}

template <> void TrackedKeys::_Insert_n(iterator where, size_type count, const value_type &value)
{
#if _HAS_ITERATOR_DEBUGGING
    if (where._Mycont != this || where._Myptr < _Myfirst || _Mylast < where._Myptr)
        _DEBUG_ERROR("vector insert iterator outside range");
#endif
    const_iterator insertion = where;
    value_type saved = value; // The original value can be an element of this vector.
    size_type available = capacity();
    if (count == 0) {
        return;
    } else if (max_size() - size() < count) {
        _Xlen();
        __assume(0);
    } else if (available < size() + count) {
        available = max_size() - available / 2 < available ? 0 : available + available / 2;
        if (available < size() + count)
            available = size() + count;
        pointer allocation = this->_Alval.allocate(available);
        pointer next = allocation;
        _TRY_BEGIN
        next = _Umove(_Myfirst, _VEC_ITER_BASE(insertion), allocation);
        next = _Ufill(next, count, saved);
        _Umove(_VEC_ITER_BASE(insertion), _Mylast, next);
        _CATCH_ALL
        _Destroy(allocation, next);
        this->_Alval.deallocate(allocation, available);
        _RERAISE;
        _CATCH_END

        count += size();
        if (_Myfirst != 0) {
            _Destroy(_Myfirst, _Mylast);
            this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
        }
#if _HAS_ITERATOR_DEBUGGING
        this->_Orphan_all();
#endif
        _Myend = allocation + available;
        _Mylast = allocation + count;
        _Myfirst = allocation;
    } else if ((_Mylast - _VEC_ITER_BASE(insertion)) < count) {
        _Umove(_VEC_ITER_BASE(insertion), _Mylast, _VEC_ITER_BASE(insertion) + count);
        _TRY_BEGIN
        _Ufill(_Mylast, count - (_Mylast - _VEC_ITER_BASE(insertion)), saved);
        _CATCH_ALL
        _Destroy(_VEC_ITER_BASE(insertion) + count, _Mylast + count);
        _RERAISE;
        _CATCH_END
        _Mylast += count;
#if _HAS_ITERATOR_DEBUGGING
        _Orphan_range(where._Myptr, _Mylast);
#endif
        fill(_VEC_ITER_BASE(insertion), _Mylast - count, saved);
    } else {
        pointer old_end = _Mylast;
        _Mylast = _Umove(old_end - count, old_end, _Mylast);
#if _HAS_ITERATOR_DEBUGGING
        _Orphan_range(where._Myptr, _Mylast);
#endif
        stdext::_Unchecked_move_backward(_VEC_ITER_BASE(insertion), old_end - count, old_end);
        fill(_VEC_ITER_BASE(insertion), _VEC_ITER_BASE(insertion) + count, saved);
    }
}

template __declspec(noinline) TrackedKeys::iterator TrackedKeys::insert(iterator,
                                                                        const value_type &);
