#include <string>

// The outlined equality operator calls the same checked compare as br and ruby.
extern template int std::string::compare(size_t, size_t, const char *, size_t) const;
template bool std::operator==(const std::string &, const char *);

// The token constructor calls the counted C-string assign with its ordinary ABI.
template std::string &std::string::assign(const char *, size_t);
