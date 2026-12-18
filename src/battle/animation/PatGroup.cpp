#include "PatResourceContracts.hpp"

namespace th105 {

PatGroup::PatGroup()
{
    records.clear();
    field_10 = 0;
    field_12 = 0;
}

PatGroup::~PatGroup()
{
    records.clear();
}

} // namespace th105
