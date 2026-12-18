#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <cstring>
#include <new>

extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

namespace th105 {

BgmLoadServiceView g_bgm_service;

BgmLoadManagerView::BgmLoadManagerView() : generation_30(0)
{
}

BgmLoadManagerView::~BgmLoadManagerView()
{
    for (unsigned index = 0; index < streams.size(); ++index)
        delete streams[index];
}

BgmStreamRuntime *BgmLoadManagerView::acquire(BgmHandleResult &result)
{
    struct Lock {
        explicit Lock(CriticalSectionWrapper &owner) : section(&owner.critical_section_04)
        {
            EnterCriticalSection(section);
        }
        ~Lock() { LeaveCriticalSection(section); }
        Win32CriticalSection24 *section;
    } guard(lock_34);

    ResourceHandleToken &token = *reinterpret_cast<ResourceHandleToken *>(&result.value);
    unsigned slot;
    if (free.empty()) {
        slot = streams.size();
        token.slot_00 = static_cast<unsigned short>(slot);
        if (++generation_30 > 0xffff)
            generation_30 = 1;
        token.generation_02 = static_cast<unsigned short>(generation_30);
        streams.push_back(new BgmStreamRuntime);
        generations.push_back(token.generation_02);
    } else {
        slot = free.back();
        token.slot_00 = static_cast<unsigned short>(slot);
        if (++generation_30 > 0xffff)
            generation_30 = 1;
        token.generation_02 = static_cast<unsigned short>(generation_30);
        free.pop_back();
        const unsigned generation = token.generation_02;
        generations[slot] = generation;
        BgmStreamRuntime *stream = streams.at(slot);
        if (stream)
            new (stream) BgmStreamRuntime;
    }
    return streams.at(slot);
}

BgmHandleResult BgmLoadServiceView::allocate_handle()
{
    BgmHandleResult result;
    manager_38.acquire(result);
    return result;
}

BgmLoadServiceView::BgmLoadServiceView()
    : playback_event(0), loading_event(0), running(false)
{
}

void BgmLoadServiceView::shutdown()
{
    running = false;
    if (loading_event)
        SetEvent(loading_event);
    workers_00[0].wait_for_exit();
    workers_00[1].wait_for_exit();
    if (playback_event) {
        CloseHandle(playback_event);
        playback_event = 0;
    }
    if (loading_event) {
        CloseHandle(loading_event);
        loading_event = 0;
    }
    for (std::list<BgmHandleResult>::iterator it = active_88.begin(); it != active_88.end(); ++it)
        manager_38.release(it->value);
    for (std::list<BgmHandleResult>::iterator it = pending_94.begin(); it != pending_94.end(); ++it)
        manager_38.release(it->value);
    for (std::list<BgmHandleResult>::iterator it = retired_a0.begin(); it != retired_a0.end(); ++it)
        manager_38.release(it->value);
    active_88.clear();
    pending_94.clear();
    retired_a0.clear();
}

} // namespace th105
