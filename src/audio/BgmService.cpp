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
    for (unsigned index = 0; index < streams_04.size(); ++index)
        delete streams_04[index];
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
    if (free_24.empty()) {
        slot = streams_04.size();
        token.slot_00 = static_cast<unsigned short>(slot);
        if (++generation_30 > 0xffff)
            generation_30 = 1;
        token.generation_02 = static_cast<unsigned short>(generation_30);
        streams_04.push_back(new BgmStreamRuntime);
        generations_14.push_back(token.generation_02);
    } else {
        slot = free_24.back();
        token.slot_00 = static_cast<unsigned short>(slot);
        if (++generation_30 > 0xffff)
            generation_30 = 1;
        token.generation_02 = static_cast<unsigned short>(generation_30);
        free_24.pop_back();
        const unsigned generation = token.generation_02;
        generations_14[slot] = generation;
        BgmStreamRuntime *stream = streams_04.at(slot);
        if (stream)
            new (stream) BgmStreamRuntime;
    }
    return streams_04.at(slot);
}

BgmHandleResult BgmLoadServiceView::allocate_handle()
{
    BgmHandleResult result;
    manager_38.acquire(result);
    return result;
}

BgmLoadServiceView::BgmLoadServiceView()
    : playback_event_10(0), loading_event_14(0), running_18(false)
{
}

void BgmLoadServiceView::shutdown()
{
    running_18 = false;
    if (loading_event_14)
        SetEvent(loading_event_14);
    workers_00[0].wait_for_exit();
    workers_00[1].wait_for_exit();
    if (playback_event_10) {
        CloseHandle(playback_event_10);
        playback_event_10 = 0;
    }
    if (loading_event_14) {
        CloseHandle(loading_event_14);
        loading_event_14 = 0;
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
