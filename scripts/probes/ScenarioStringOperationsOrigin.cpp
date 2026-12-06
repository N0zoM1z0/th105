#include <string>

typedef std::string::size_type StringSize;
template std::string &std::string::assign(const std::string &, StringSize, StringSize);
template std::string &std::string::append(const std::string &, StringSize, StringSize);
template std::string &std::string::append(const char *, StringSize);

template std::string std::operator+(const char *, const std::string &);
template std::string std::operator+(const std::string &, const char *);
template std::string std::operator+(const std::string &, const std::string &);

template int std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::compare(const char *) const;

template std::_String_const_iterator<char, std::char_traits<char>,
    std::allocator<char> > &std::_String_const_iterator<char,
    std::char_traits<char>, std::allocator<char> >::operator+=(int);
