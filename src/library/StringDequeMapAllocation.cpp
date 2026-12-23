#include <string>

// Map allocation used by deque<string>::_Growmap.
template std::string **std::_Allocate(unsigned int, std::string **);
