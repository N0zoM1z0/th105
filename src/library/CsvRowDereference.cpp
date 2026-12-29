#include <deque>
#include <string>

// Checked access to a row of the VC8 deque.
template const std::deque<std::string> &
std::_Deque_const_iterator<std::deque<std::string>, std::allocator<std::deque<std::string> >,
                           true>::operator*() const;
