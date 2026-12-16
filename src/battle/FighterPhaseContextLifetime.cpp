#include "FighterPhaseContext.hpp"
#include "BattleSetup.hpp"

#include <windows.h>
#include <string.h>

template void std::list<th105::FighterPhaseObjectView *>::push_back(th105::FighterPhaseObjectView *const &);
template void std::list<th105::FighterPhaseInitRequest>::push_back(const th105::FighterPhaseInitRequest &);

namespace th105 {

struct FighterPhaseOwnedHandle {
    virtual ~FighterPhaseOwnedHandle();
};

unsigned long __stdcall pending_worker_entry(void *context);
unsigned long __stdcall released_worker_entry(void *context);

FighterPhaseContext::FighterPhaseContext()
{
    BattleThreadHandle *pending_worker = &worker0_10;
    BattleThreadHandle *released_worker = &worker1_18;
    g_fighter_phase_context = this;
    running_0c = 1;
    wake_20 = CreateEventA(0, FALSE, FALSE, 0);
    done_24 = CreateEventA(0, FALSE, FALSE, 0);
    pending_worker->start(pending_worker_entry, this);
    released_worker->start(released_worker_entry, this);
    released_worker->set_priority(THREAD_PRIORITY_IDLE);
    memset(owned_slots_028, 0, sizeof(owned_slots_028));
    memset(active_slots_034, 0, sizeof(active_slots_034));
}

FighterPhaseContext::~FighterPhaseContext()
{
    running_0c = 0;
    SetEvent(wake_20);
    SetEvent(done_24);
    worker0_10.wait_for_exit();
    worker1_18.wait_for_exit();
    CloseHandle(wake_20);
    CloseHandle(done_24);

    while (released_48.size() != 0) {
        FighterPhaseObjectView *handle = released_48.front();
        if (handle != 0)
            delete reinterpret_cast<FighterPhaseOwnedHandle *>(handle);
        released_48.pop_front();
    }

    for (int i = 0; i < 3; ++i) {
        if (owned_slots_028[i] != 0) {
            delete reinterpret_cast<FighterPhaseOwnedHandle *>(owned_slots_028[i]);
            owned_slots_028[i] = 0;
        }
    }
}


void FighterPhaseContext::pending_worker_loop_464d40()
{
    while (running_0c) {
        WaitForSingleObject(wake_20, INFINITE);
        while (pending_00.size() != 0) {
            reinterpret_cast<BattleSlotState *>(this)->create_fighter_for_slot(
                pending_00.front().slot,
                pending_00.front().side);
            pending_00.pop_front();
        }
    }
}

void FighterPhaseContext::release_slots_and_signal_464f90()
{
    for (int i = 0; i < 3; ++i) {
        active_slots_034[i] = 0;
        released_48.push_back(owned_slots_028[i]);
        owned_slots_028[i] = 0;
    }
    fighters_038.clear();
    SetEvent(done_24);
}

void FighterPhaseContext::swap_slots_4642b0(
    unsigned first,
    unsigned second)
{
    FighterPhaseObjectView *pointer = owned_slots_028[first];
    owned_slots_028[first] = owned_slots_028[second];
    owned_slots_028[second] = pointer;
    unsigned char a = active_slots_034[second];
    unsigned char b = active_slots_034[first];
    active_slots_034[first] = a;
    active_slots_034[second] = b;
}

unsigned long __stdcall pending_worker_entry(void *context)
{
    if (CoInitialize(0) >= 0) {
        static_cast<FighterPhaseContext *>(context)->pending_worker_loop_464d40();
        CoUninitialize();
    }
    return 0;
}

unsigned long __stdcall released_worker_entry(void *context)
{
    if (CoInitialize(0) >= 0) {
        static_cast<FighterPhaseContext *>(context)->released_worker_loop_464dd0();
        CoUninitialize();
    }
    return 0;
}

void FighterPhaseContext::released_worker_loop_464dd0()
{
    while (running_0c) {
        WaitForSingleObject(done_24, INFINITE);
        while (released_48.size() != 0) {
            FighterPhaseObjectView *handle = released_48.front();
            if (handle != 0)
                delete reinterpret_cast<FighterPhaseOwnedHandle *>(handle);
            released_48.pop_front();
        }
    }
}

void FighterPhaseContext::reset_slot_state_465040()
{
    fighters_038.clear();
    for (int i = 0; i < 3; ++i) {
        FighterPhaseObjectView *&owned = owned_slots_028[i];
        if (owned != 0 && active_slots_034[i] != 0)
            fighters_038.push_back(owned);
    }
}

} // namespace th105
