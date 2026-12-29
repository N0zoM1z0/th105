#include <string>

// The checked string operations used by command parsers and menus.
template std::string &std::string::assign(const char *, std::size_t);
template std::string &std::string::assign(const std::string &, std::size_t, std::size_t);
template std::string &std::string::append(const char *, std::size_t);
template std::string std::operator+(const char *, const std::string &);
template std::string std::operator+(const std::string &, const char *);
