#include <list>

// 0x0046B1D0 and 0x0046B1F0: the battle manager's collision-list arrays are
// built and torn down through the list's out-of-line constructor and
// destructor.
template std::list<void *>::list();
template std::list<void *>::~list();
