#include <string>

// The checked factory map's key comparison calls this SDK overload.
template int std::basic_string<char, std::char_traits<char>, std::allocator<char> >::compare(
    size_t, size_t, const char *, size_t) const;
