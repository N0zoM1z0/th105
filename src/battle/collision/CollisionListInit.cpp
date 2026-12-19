#include <list>

class AttackObject;

// 0x0046B1D0 and 0x0046B1F0: the battle manager's collision-list arrays are
// built and torn down through the list's out-of-line constructor and
// destructor.
template std::list< ::AttackObject *>::list();
template std::list< ::AttackObject *>::~list();
