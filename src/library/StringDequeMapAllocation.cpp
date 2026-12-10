#include <string>

// Preserve the VC8 cdecl allocation boundary used by deque<string>::_Growmap.
template std::string **std::_Allocate(unsigned int, std::string **);
