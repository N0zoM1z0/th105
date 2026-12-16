#include <string>

// The command parsers share the checked VC8 string assignment implementation.
template std::string &std::string::assign(const char *, std::size_t);
