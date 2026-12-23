#include "engine/D3DBackend.hpp"
#include "platform/ApplicationState.hpp"
#include "engine/D3DBackendReset.hpp"
#include <windows.h>

namespace th105 {
void ApplicationState::run()
{
    MSG message;
    void *event = CreateEventA(0, 0, 0, 0);
    while (running) {
        if (PeekMessageA(&message, 0, 0, 0, 0)) {
            if (!GetMessageA(&message, 0, 0, 0))
                break;
            TranslateMessage(&message);
            DispatchMessageA(&message);
        } else {
            if (g_d3d_backend.device)
                g_d3d_backend.cooperative_result =
                    g_d3d_backend.device->TestCooperativeLevel();
            if (g_d3d_backend.cooperative_result == D3DDeviceNotReset)
                reset_application_d3d_device();
            WaitForSingleObject(event, 4);
        }
    }
    CloseHandle(event);
}
typedef char ApplicationRunningOffset[offsetof(ApplicationState, running) == 0x4c ? 1 : -1];
} // namespace th105
