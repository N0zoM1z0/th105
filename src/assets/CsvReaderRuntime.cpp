#include "CsvContext.hpp"

#include <stdlib.h>

template void th105::CsvContext::Rows::_Tidy();

namespace th105 {

int CsvContext::next_int()
{
    if (row == rows.end())
        return 0;
    if (field == row->end())
        return 0;
    Row::iterator current = field;
    ++field;
    return atoi(current->c_str());
}

void CsvContext::next_string(std::string &out)
{
    if (row == rows.end()) {
        out = "";
    } else if (field == row->end()) {
        out = "";
    } else {
        Row::iterator current = field;
        ++field;
        out = *current;
    }
}

} // namespace th105
