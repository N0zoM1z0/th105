#include <vector>

struct IDirect3DTexture9;

// The checked slot accessor.
template std::vector<IDirect3DTexture9 **>::reference
    std::vector<IDirect3DTexture9 **>::at(std::size_t);
