#include "InputCluster.hpp"

typedef std::vector<unsigned char> TrackedKeys;
extern template void TrackedKeys::_Xlen();

// Keep the checked insert and bulk fill in the growth CIL input.
template<> __declspec(noinline) unsigned char *TrackedKeys::_Ufill(pointer, size_type, const value_type &);
extern template TrackedKeys::iterator TrackedKeys::insert(iterator, const unsigned char &);

template<> void TrackedKeys::push_back(const value_type &value)
{
    if (size() < capacity()) {
#if _HAS_ITERATOR_DEBUGGING
        _Orphan_range(_Mylast, _Mylast);
#endif
        pointer placement = _Mylast;
        stdext::unchecked_uninitialized_fill_n(placement, 1, value, this->_Alval);
        _Mylast = placement + 1;
    } else {
        insert(end(), value);
    }
}

#include "InputStateTableUpdate.cpp"
