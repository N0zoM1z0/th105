#include "CCriticalSection.hpp"

namespace th105 {


CCriticalSection::CCriticalSection()
{
    InitializeCriticalSection(&native);
}

CCriticalSection::~CCriticalSection()
{
    DeleteCriticalSection(&native);
}

void CCriticalSection::enter()
{
    EnterCriticalSection(&native);
}

void CCriticalSection::leave()
{
    LeaveCriticalSection(&native);
}

} // namespace th105
