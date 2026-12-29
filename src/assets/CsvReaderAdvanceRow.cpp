#include "CsvContext.hpp"

// The checked mutable iterator delegates its row access to this SDK member.
extern template const std::deque<std::string> &
std::_Deque_const_iterator<std::deque<std::string>, std::allocator<std::deque<std::string> >,
                           true>::operator*() const;

namespace th105 {

bool CsvContext::advance_row()
{
    if (row == rows.end())
        return false;
    ++row;
    if (row == rows.end())
        return false;
    field = row->begin();
    return true;
}

} // namespace th105
