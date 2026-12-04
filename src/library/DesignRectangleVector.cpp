#include "engine/TextureHandleValue.hpp"
#include "ui/DesignTextureRectangle.hpp"
#include <vector>

// Native COFF providers for the loader's std::vector construction and cleanup.
template th105::DesignTextureRectangle *std::_Allocate(
    unsigned int, th105::DesignTextureRectangle *);
template void std::_Uninit_fill_n(th105::DesignTextureRectangle *, unsigned int,
    const th105::DesignTextureRectangle &, std::allocator<th105::DesignTextureRectangle> &,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
template std::vector<th105::DesignTextureRectangle>::~vector();

// std::vector<DesignTextureHandle>::_Insert_n calls the cdecl allocator.
template th105::DesignTextureHandle *std::_Allocate(
    unsigned int, th105::DesignTextureHandle *);
