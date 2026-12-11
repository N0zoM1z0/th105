// Use the original Boost templates, keeping the catalog's static storage
// accessor out of line as at the native get_catalog_name call site.
#define NDEBUG
#include <boost/regex.hpp>

template __declspec(noinline) std::string &boost::w32_regex_traits<char>::get_catalog_name_inst();
template std::string boost::w32_regex_traits<char>::get_catalog_name();
