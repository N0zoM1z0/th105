#include "PlayerSlotRecord.hpp"

namespace th105 {

PlayerSlotRecord::PlayerSlotRecord()
    : texture_000(0), sprite_004(), string_098(), string_0b4(), input_0d0(),
      decks_1ac()
{
    texture_000.value = 0;
    input_owner_138 = &input_0d0;
}

} // namespace th105
