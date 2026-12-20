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
    for (std::list<BgmHandleResult>::iterator it = active_88.begin(); it != active_88.end(); ++it)
        manager.release(it->value);
    for (std::list<BgmHandleResult>::iterator it = pending_94.begin(); it != pending_94.end(); ++it)
        manager.release(it->value);
    for (std::list<BgmHandleResult>::iterator it = retired_a0.begin(); it != retired_a0.end(); ++it)
        manager.release(it->value);
    active_88.clear();
    pending_94.clear();
    retired_a0.clear();
}

} // namespace th105
