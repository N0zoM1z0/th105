#include "audio/BgmService.hpp"

extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

namespace th105 {

BgmService g_bgm_service;

BgmService::BgmService()
{
    playback_event = 0;
    loading_event = 0;
    running = false;
}

BgmService::~BgmService() {}

void BgmService::shutdown()
{
    running = false;
    if (loading_event)
        SetEvent(loading_event);
    playback_thread.wait_for_exit();
    loading_thread.wait_for_exit();
    if (playback_event) {
        CloseHandle(playback_event);
        playback_event = 0;
    }
    if (loading_event) {
        CloseHandle(loading_event);
        loading_event = 0;
    }
    for (std::list<BgmHandleResult>::iterator it = active_handles.begin(); it != active_handles.end(); ++it)
        manager.release(it->value);
    for (std::list<BgmHandleResult>::iterator it = pending_load_handles.begin(); it != pending_load_handles.end(); ++it)
        manager.release(it->value);
    for (std::list<BgmHandleResult>::iterator it = retired_handles.begin(); it != retired_handles.end(); ++it)
        manager.release(it->value);
    active_handles.clear();
    pending_load_handles.clear();
    retired_handles.clear();
}

} // namespace th105
