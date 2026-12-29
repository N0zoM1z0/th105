#pragma once

#include <map>

class CDesignObjectBase;
typedef std::_Tree<
    std::_Tmap_traits<unsigned int, CDesignObjectBase *, std::less<unsigned int>,
                      std::allocator<std::pair<const unsigned int, CDesignObjectBase *> >, false> >
    DesignLoaderTree;

// The tree allocates one node at a time.
struct DesignLoaderNodeType : DesignLoaderTree {
    typedef _Nodeptr Pointer;
};
template __forceinline DesignLoaderNodeType::Pointer std::_Allocate(size_t,
                                                                    DesignLoaderNodeType::Pointer);

// Keep the SDK rotations for the inside-child cases. The outer rotations
// belong to the insertion fixup and also finish the parent/color updates.
template __declspec(noinline) void DesignLoaderTree::_Lrotate(DesignLoaderTree::_Nodeptr);
template __declspec(noinline) void DesignLoaderTree::_Rrotate(DesignLoaderTree::_Nodeptr);

template <>
DesignLoaderTree::iterator DesignLoaderTree::_Insert(bool add_left, _Nodeptr where,
                                                     const value_type &value)
{
    if (max_size() - 1 <= _Mysize)
        _THROW(length_error, "map/set<T> too long");
    _Nodeptr inserted = _Buynode(_Myhead, where, _Myhead, value, _Red);
    ++_Mysize;
    if (where == _Myhead) {
        _Root() = inserted;
        _Lmost() = inserted;
        _Rmost() = inserted;
    } else if (add_left) {
        _Left(where) = inserted;
        if (where == _Lmost())
            _Lmost() = inserted;
    } else {
        _Right(where) = inserted;
        if (where == _Rmost())
            _Rmost() = inserted;
    }

    for (_Nodeptr node = inserted; _Color(_Parent(node)) == _Red;) {
        if (_Parent(node) == _Left(_Parent(_Parent(node)))) {
            where = _Right(_Parent(_Parent(node)));
            if (_Color(where) == _Red) {
                _Color(_Parent(node)) = _Black;
                _Color(where) = _Black;
                _Color(_Parent(_Parent(node))) = _Red;
                node = _Parent(_Parent(node));
            } else {
                if (node == _Right(_Parent(node))) {
                    node = _Parent(node);
                    _Lrotate(node);
                }
                _Color(_Parent(node)) = _Black;
                _Color(_Parent(_Parent(node))) = _Red;
                _Nodeptr pivot = _Parent(_Parent(node));
                _Nodeptr promoted = _Left(pivot);
                _Left(pivot) = _Right(promoted);
                if (!_Isnil(_Right(promoted)))
                    _Parent(_Right(promoted)) = pivot;
                _Parent(promoted) = _Parent(pivot);
                if (pivot == _Root())
                    _Root() = promoted;
                else if (pivot == _Right(_Parent(pivot)))
                    _Right(_Parent(pivot)) = promoted;
                else
                    _Left(_Parent(pivot)) = promoted;
                _Right(promoted) = pivot;
                _Parent(pivot) = promoted;
            }
        } else {
            where = _Left(_Parent(_Parent(node)));
            if (_Color(where) == _Red) {
                _Color(_Parent(node)) = _Black;
                _Color(where) = _Black;
                _Color(_Parent(_Parent(node))) = _Red;
                node = _Parent(_Parent(node));
            } else {
                if (node == _Left(_Parent(node))) {
                    node = _Parent(node);
                    _Rrotate(node);
                }
                _Color(_Parent(node)) = _Black;
                _Color(_Parent(_Parent(node))) = _Red;
                _Nodeptr pivot = _Parent(_Parent(node));
                _Nodeptr promoted = _Right(pivot);
                _Right(pivot) = _Left(promoted);
                if (!_Isnil(_Left(promoted)))
                    _Parent(_Left(promoted)) = pivot;
                _Parent(promoted) = _Parent(pivot);
                if (pivot == _Root())
                    _Root() = promoted;
                else if (pivot == _Left(_Parent(pivot)))
                    _Left(_Parent(pivot)) = promoted;
                else
                    _Right(_Parent(pivot)) = promoted;
                _Left(promoted) = pivot;
                _Parent(pivot) = promoted;
            }
        }
    }
    _Color(_Root()) = _Black;
    return _TREE_ITERATOR(inserted);
}
