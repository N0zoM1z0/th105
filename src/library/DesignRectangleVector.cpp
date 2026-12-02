#include "ui/DesignTextureRectangle.hpp"
#include <vector>

// Native compiler-library context for the shared rectangle-vector cleanup ABI.
template std::vector<th105::DesignTextureRectangle>::~vector();
