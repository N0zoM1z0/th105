#pragma once

#include "assets/PackageArchiveStore.hpp"

typedef std::_Tree<
    std::_Tmap_traits<unsigned int, th105::PackageFileIndexNode, std::less<unsigned int>,
                      th105::PackageEntryMap::allocator_type, false> >
    PackageIndexTree;
