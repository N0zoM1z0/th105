#pragma once
namespace th105 {
// Four-byte value element: the cleanup assigns element by element, not with
// memmove.
struct DesignTextureHandle {
    unsigned int value;
    DesignTextureHandle(unsigned int token = 0) : value(token) {}
    operator unsigned int() const { return value; }
};

} // namespace th105
