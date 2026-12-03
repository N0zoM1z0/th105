#include "CsvReaderNativeView.hpp"

// The checked mutable iterator delegates its row access to this SDK member.
extern template const std::deque<std::string> &std::_Deque_const_iterator<
    std::deque<std::string>, std::allocator<std::deque<std::string> >, true>::operator*() const;

namespace th105 {

bool CsvReaderNativeView::advance_row_40f680()
{
    if (row_it_14 == rows_00.end())
        return false;
    ++row_it_14;
    if (row_it_14 == rows_00.end())
        return false;
    field_it_20 = row_it_14->begin();
    return true;
}

} // namespace th105
