#include "CsvReaderNativeView.hpp"

#include <stdlib.h>

namespace th105 {

int CsvReaderNativeView::next_int_40f480()
{
    if (row_it_14 == rows_00.end())
        return 0;
    if (field_it_20 == row_it_14->end())
        return 0;
    CsvRow::iterator current = field_it_20;
    ++field_it_20;
    return atoi(current->c_str());
}

void CsvReaderNativeView::next_string_40f580(std::string &out)
{
    if (row_it_14 == rows_00.end()) {
        out = "";
    } else if (field_it_20 == row_it_14->end()) {
        out = "";
    } else {
        CsvRow::iterator current = field_it_20;
        ++field_it_20;
        out = *current;
    }
}

void CsvReaderNativeView::clear_rows_40fdb0() throw()
{
    rows_00.clear();
}

} // namespace th105
