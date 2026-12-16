#include <vector>

struct IDirect3DTexture9;

// Keep the checked slot accessor at the native call boundary.
template std::vector<IDirect3DTexture9 **>::reference
    std::vector<IDirect3DTexture9 **>::at(std::size_t);
