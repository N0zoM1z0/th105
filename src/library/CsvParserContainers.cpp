#include <deque>
#include <string>

// The CSV parser calls these checked VC8 SDK members through the ordinary
// thiscall ABI. Compile them outside CIL to preserve that call boundary.
template __declspec(noinline) void std::deque<std::deque<std::string> >::_Tidy();

// Keep both constructor layers inline so end() owns the range check.
template __forceinline std::_String_iterator<char, std::char_traits<char>, std::allocator<char> >::_String_iterator(
    char *, const std::_Container_base *);
template __forceinline std::_String_const_iterator<char, std::char_traits<char>, std::allocator<char> >::_String_const_iterator(
    const char *, const std::_Container_base *);
template __declspec(noinline) std::string::iterator std::string::end();

template __declspec(noinline) void std::deque<std::string>::push_back(const std::string &);
template __declspec(noinline) std::string::iterator std::string::insert(std::string::iterator, char);
template std::string **std::_Allocate(unsigned int, std::string **);
