#include <string>

// The command parsers share the checked VC8 string assignment implementation.
template std::string &std::string::assign(const char *, std::size_t);
template std::string &std::string::assign(const std::string &, std::size_t, std::size_t);
