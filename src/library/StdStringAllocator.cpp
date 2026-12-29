#include <string>

// VC8 library method at 0x004102D0.
template void std::allocator<std::string>::destroy(std::string *);

// The allocation helper at 0x004103C0.
template std::string *std::_Allocate(unsigned int, std::string *);
