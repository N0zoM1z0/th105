#include "battle/scenario/ScenarioData.hpp"

template std::list<th105::ScenarioRenderEntry>::_Nodeptr
std::list<th105::ScenarioRenderEntry>::_Buynode(
    std::list<th105::ScenarioRenderEntry>::_Nodeptr,
    std::list<th105::ScenarioRenderEntry>::_Nodeptr,
    const th105::ScenarioRenderEntry &);

template void std::list<th105::ScenarioRenderEntry>::_Incsize(
    std::list<th105::ScenarioRenderEntry>::size_type);
