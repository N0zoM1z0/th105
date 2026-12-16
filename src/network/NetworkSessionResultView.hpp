#pragma once

class CInputManager;

namespace th105 {

struct PlayerSlotRecord;
struct ReplayStorageLifetime;

// Method-facing view of the result fields shared by the network scene owners.
// The primary slot +4 resets the session's input state before the nameplate is built.
class NetworkSessionResultView {
public:
    virtual void slot_00();
    virtual void reset_slot_04();

    void bind_result_input(CInputManager *input, PlayerSlotRecord *player_records);
    void finalize_result_binding_44dcb0();

    CInputManager *primary_input() { return field<CInputManager *>(0x1f0); }
    CInputManager *alternate_input() { return field<CInputManager *>(0x1f8); }
    ReplayStorageLifetime *&local_replay() { return field<ReplayStorageLifetime *>(0x6b4); }

private:
    template <typename T>
    __forceinline T &field(unsigned offset)
    {
        return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(this) + offset);
    }
};

} // namespace th105
