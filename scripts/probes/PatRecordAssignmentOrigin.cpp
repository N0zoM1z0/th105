#include "../../src/battle/PatResourceContracts.hpp"

// Request the real implicit assignment operator; no copied implementation.
typedef th105::CharacterFrameData &(th105::CharacterFrameData::*PatAssignmentMember)(
    const th105::CharacterFrameData &);
PatAssignmentMember instantiate_pat_record_assignment =
    &th105::CharacterFrameData::operator=;
