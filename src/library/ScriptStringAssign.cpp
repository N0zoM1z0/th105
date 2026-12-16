#include <string>

// Command parsers and menu views share the checked VC8 string operations.
template std::string &std::string::assign(const char *, std::size_t);
template std::string &std::string::assign(const std::string &, std::size_t, std::size_t);
template std::string &std::string::append(const char *, std::size_t);
template std::string std::operator+(const char *, const std::string &);
template std::string std::operator+(const std::string &, const char *);
