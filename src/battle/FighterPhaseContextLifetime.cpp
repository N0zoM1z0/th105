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
    BattleThreadHandle *pending_worker = &worker0;
    BattleThreadHandle *released_worker = &worker1;
    g_fighter_phase_context = this;
    running = 1;
    wake = CreateEventA(0, FALSE, FALSE, 0);
    done = CreateEventA(0, FALSE, FALSE, 0);
    pending_worker->start(pending_worker_entry, this);
    released_worker->start(released_worker_entry, this);
    released_worker->set_priority(THREAD_PRIORITY_IDLE);
    memset(owned_slots, 0, sizeof(owned_slots));
    memset(active_slots, 0, sizeof(active_slots));
}

FighterPhaseContext::~FighterPhaseContext()
{
    running = 0;
    SetEvent(wake);
    SetEvent(done);
    worker0.wait_for_exit();
    worker1.wait_for_exit();
    CloseHandle(wake);
    CloseHandle(done);

    while (released.size() != 0) {
        FighterPhaseObjectView *handle = released.front();
        if (handle != 0)
            delete reinterpret_cast<FighterPhaseOwnedHandle *>(handle);
        released.pop_front();
    }

    for (int i = 0; i < 3; ++i) {
        if (owned_slots[i] != 0) {
            delete reinterpret_cast<FighterPhaseOwnedHandle *>(owned_slots[i]);
            owned_slots[i] = 0;
        }
    }
}


void FighterPhaseContext::pending_worker_loop_464d40()
{
    while (running) {
        WaitForSingleObject(wake, INFINITE);
        while (pending.size() != 0) {
            reinterpret_cast<BattleSlotState *>(this)->create_fighter_for_slot(
                pending.front().slot,
                pending.front().side);
            pending.pop_front();
        }
    }
}

void FighterPhaseContext::release_slots_and_signal_464f90()
{
    for (int i = 0; i < 3; ++i) {
        active_slots[i] = 0;
        released.push_back(owned_slots[i]);
        owned_slots[i] = 0;
    }
    fighters.clear();
    SetEvent(done);
}

void FighterPhaseContext::swap_slots_4642b0(
    unsigned first,
    unsigned second)
{
    FighterPhaseObjectView *pointer = owned_slots[first];
    owned_slots[first] = owned_slots[second];
    owned_slots[second] = pointer;
    unsigned char a = active_slots[second];
    unsigned char b = active_slots[first];
    active_slots[first] = a;
    active_slots[second] = b;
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
    while (running) {
        WaitForSingleObject(done, INFINITE);
        while (released.size() != 0) {
            FighterPhaseObjectView *handle = released.front();
            if (handle != 0)
                delete reinterpret_cast<FighterPhaseOwnedHandle *>(handle);
            released.pop_front();
        }
    }
}

void FighterPhaseContext::reset_slot_state_465040()
{
    fighters.clear();
    for (int i = 0; i < 3; ++i) {
        FighterPhaseObjectView *&owned = owned_slots[i];
        if (owned != 0 && active_slots[i] != 0)
            fighters.push_back(owned);
    }
}

} // namespace th105
