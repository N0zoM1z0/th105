#pragma once

#include "PackageIndexTree.hpp"

// The inner right rotation uses the shared SDK entry. The outer right
// rotation stays in the insertion fixup, like both left rotations.
extern template void PackageIndexTree::_Rrotate(PackageIndexTree::_Nodeptr);

template <>
PackageIndexTree::iterator PackageIndexTree::_Insert(bool add_left, _Nodeptr where,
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
                _Lrotate(_Parent(_Parent(node)));
            }
        }
    }
    _Color(_Root()) = _Black;
    return _TREE_ITERATOR(inserted);
}
