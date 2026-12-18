#include "engine/D3DBackend.hpp"
#include "platform/ApplicationState.hpp"

namespace th105 {
struct ApplicationMessage28 {
    void *window_00;
    unsigned message_04;
    unsigned wparam;
    long lparam;
    unsigned time;
    long point_x, point_y;
};
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(ApplicationMessage28 *, void *, unsigned, unsigned, unsigned);
extern "C" __declspec(dllimport) int __stdcall GetMessageA(ApplicationMessage28 *, void *, unsigned, unsigned);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const ApplicationMessage28 *);
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(const ApplicationMessage28 *);
bool __cdecl reset_application_d3d_device();
void ApplicationState::run()
{
    ApplicationMessage28 message;
    void *event = CreateEventA(0, 0, 0, 0);
    while (running) {
        if (PeekMessageA(&message, 0, 0, 0, 0)) {
            if (!GetMessageA(&message, 0, 0, 0))
                break;
            TranslateMessage(&message);
            DispatchMessageA(&message);
        } else {
            if (g_d3d_backend.device_020)
                g_d3d_backend.cooperative_result =
                    g_d3d_backend.device_020->TestCooperativeLevel();
            if (g_d3d_backend.cooperative_result == static_cast<long>(0x88760869u))
                reset_application_d3d_device();
            WaitForSingleObject(event, 4);
        }
    }
    CloseHandle(event);
}
typedef char ApplicationMessageSize[sizeof(ApplicationMessage28) == 28 ? 1 : -1];
typedef char ApplicationRunningOffset[offsetof(ApplicationState, running) == 0x4c ? 1 : -1];
} // namespace th105
