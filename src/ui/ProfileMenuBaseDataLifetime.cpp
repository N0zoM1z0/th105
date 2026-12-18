#include "PlayerSlotRecord.hpp"

namespace th105 {

PlayerSlotRecord::PlayerSlotRecord()
    : texture(0), sprite_004(), string_098(), string_0b4(), input_0d0(),
      decks_1ac()
{
    texture.value = 0;
    input_owner = &input_0d0;
}

} // namespace th105
