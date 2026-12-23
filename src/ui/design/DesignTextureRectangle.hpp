#pragma once
#include <stddef.h>

namespace th105 {
struct DesignTextureRectangle {
    int x, y, width, height;
};
typedef char DesignTextureRectangleSize[sizeof(DesignTextureRectangle) == 16 ? 1 : -1];
typedef char DesignTextureRectangleLayout[offsetof(DesignTextureRectangle, x) == 0 &&
                                                  offsetof(DesignTextureRectangle, y) == 4 &&
                                                  offsetof(DesignTextureRectangle, width) == 8 &&
                                                  offsetof(DesignTextureRectangle, height) == 12
                                              ? 1
                                              : -1];
} // namespace th105
