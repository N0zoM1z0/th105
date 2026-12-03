#include <deque>
#include <string>

// Instantiate checked access to a row from the real VC8 deque template.
template const std::deque<std::string> &std::_Deque_const_iterator<
    std::deque<std::string>, std::allocator<std::deque<std::string> >, true>::operator*() const;
