#include "battle/BattleController.hpp"

namespace th105 {

class CriticalSectionScope {
public:
    explicit CriticalSectionScope(CriticalSectionWrapper *lock)
        : lock_(lock)
    {
        lock_->enter();
    }

    ~CriticalSectionScope()
    {
        lock_->leave();
    }

private:
    CriticalSectionWrapper *lock_;
};

unsigned char BattleInputGate::poll_synchronized_input()
{
    CriticalSectionScope scope(&lock_124);
    unsigned char available = input_104->is_input_available();
    return available & (published == consumed);
}

} // namespace th105
