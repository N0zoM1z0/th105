#include "FighterRoster.hpp"
#include "characters/Character.hpp"

#include <string.h>
#include "battle/fighter/FighterRosterLifetime.hpp"

template void std::list<th105::Character *>::push_back(th105::Character *const &);
template void std::list<th105::FighterLoadRequest>::push_back(const th105::FighterLoadRequest &);

namespace th105 {

FighterRoster::FighterRoster()
{
    BattleThreadHandle *load_worker = &load_thread;
    BattleThreadHandle *release_worker = &release_thread;
    g_fighter_roster = this;
    running = 1;
    load_event = CreateEventA(0, FALSE, FALSE, 0);
    release_event = CreateEventA(0, FALSE, FALSE, 0);
    load_worker->start(pending_worker_entry, this);
    release_worker->start(released_worker_entry, this);
    release_worker->set_priority(THREAD_PRIORITY_IDLE);
    memset(owned_slots, 0, sizeof(owned_slots));
    memset(active_slots, 0, sizeof(active_slots));
}

FighterRoster::~FighterRoster()
{
    running = 0;
    SetEvent(load_event);
    SetEvent(release_event);
    load_thread.wait_for_exit();
    release_thread.wait_for_exit();
    CloseHandle(load_event);
    CloseHandle(release_event);

    while (retired_fighters.size() != 0) {
        Character *fighter = retired_fighters.front();
        if (fighter != 0)
            delete fighter;
        retired_fighters.pop_front();
    }

    for (int i = 0; i < 3; ++i) {
        if (owned_slots[i] != 0) {
            delete owned_slots[i];
            owned_slots[i] = 0;
        }
    }
}

void FighterRoster::pending_worker_loop()
{
    while (running) {
        WaitForSingleObject(load_event, INFINITE);
        while (load_requests.size() != 0) {
            create_fighter_for_slot(load_requests.front().slot, load_requests.front().side);
            load_requests.pop_front();
        }
    }
}

void FighterRoster::release_slots_and_signal()
{
    for (int i = 0; i < 3; ++i) {
        active_slots[i] = 0;
        retired_fighters.push_back(owned_slots[i]);
        owned_slots[i] = 0;
    }
    active_fighters.clear();
    SetEvent(release_event);
}

void FighterRoster::swap_slots(unsigned first, unsigned second)
{
    Character *pointer = owned_slots[first];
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
        static_cast<FighterRoster *>(context)->pending_worker_loop();
        CoUninitialize();
    }
    return 0;
}

unsigned long __stdcall released_worker_entry(void *context)
{
    if (CoInitialize(0) >= 0) {
        static_cast<FighterRoster *>(context)->released_worker_loop();
        CoUninitialize();
    }
    return 0;
}

void FighterRoster::released_worker_loop()
{
    while (running) {
        WaitForSingleObject(release_event, INFINITE);
        while (retired_fighters.size() != 0) {
            Character *fighter = retired_fighters.front();
            if (fighter != 0)
                delete fighter;
            retired_fighters.pop_front();
        }
    }
}

void FighterRoster::rebuild_active_fighters()
{
    active_fighters.clear();
    for (int i = 0; i < 3; ++i) {
        Character *&owned = owned_slots[i];
        if (owned != 0 && active_slots[i] != 0)
            active_fighters.push_back(owned);
    }
}

} // namespace th105
