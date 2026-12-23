#include "input/InputManager.hpp"
#include <cstring>
#include <stddef.h>

void CInputManager::assign_bindings(const th105::InputBindings *source)
{
    std::memcpy(&bindings, source, sizeof(bindings));
    if (bindings.source_id >= th105::g_direct_input_backend.gamepad_count) {
        std::memset(&bindings, 0, sizeof(bindings));
        bindings.source_id = th105::InputSourceNone;
    }
}

typedef char InputBindingExtent[sizeof(th105::InputBindings) == 0x34 ? 1 : -1];
typedef char InputBindingOffset[offsetof(CInputManager, bindings) == 0x04 ? 1 : -1];
