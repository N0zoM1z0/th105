#include <string>

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> >
    NarrowString;

template NarrowString::iterator
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::erase(
    NarrowString::iterator, NarrowString::iterator);

template NarrowString::iterator
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::end();
