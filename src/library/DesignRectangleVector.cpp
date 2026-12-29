#include "engine/TextureHandleValue.hpp"
#include "ui/design/DesignTextureRectangle.hpp"
#include <vector>

// Vector construction and cleanup of the design loader.
template th105::DesignTextureRectangle *std::_Allocate(unsigned int,
                                                       th105::DesignTextureRectangle *);
template std::vector<th105::DesignTextureRectangle>::~vector();

// std::vector<DesignTextureHandle>::_Insert_n calls the cdecl allocator.
template th105::DesignTextureHandle *std::_Allocate(unsigned int, th105::DesignTextureHandle *);
