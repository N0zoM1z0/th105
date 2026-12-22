#include "NetworkBaseMembers.hpp"

namespace th105 {

NetworkInputEndpoint::NetworkInputEndpoint()
{
    input.use_injected_input = true;
    input.injected_mask = 0;
    delayed_inputs.clear();
}

NetworkInputEndpoint::~NetworkInputEndpoint()
{
}

} // namespace th105
