#include "CBaseEffectLifetime.hpp"
#include "engine/D3DBackendListener.hpp"

namespace th105 {

extern "C" long __stdcall D3DXCreateEffect(D3DDevice9 *device, const void *source_data,
                                           unsigned source_size, const void *defines,
                                           void *include_handler, unsigned flags, void *effect_pool,
                                           D3DXEffectInterface **effect, void **errors);

bool CBaseEffect::initialize(const void *data, unsigned size)
{
    if (effect_ != 0)
        return false;
    g_d3d_backend.register_reset_listener(this);
    return D3DXCreateEffect(g_d3d_backend.device, data, size, 0, 0, 0, 0, &effect_, 0) == 0;
}

} // namespace th105
