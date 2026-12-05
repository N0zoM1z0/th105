#include <deque>
#include <string>

// The CSV parser calls these checked VC8 SDK members through the ordinary
// thiscall ABI. Compile them outside CIL to preserve that call boundary.
template __declspec(noinline) void std::deque<std::deque<std::string> >::_Tidy();
template __declspec(noinline) std::string::iterator std::string::end();
