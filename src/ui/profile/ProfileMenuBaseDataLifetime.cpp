#include "PlayerSlotRecord.hpp"

namespace th105 {

PlayerSlotRecord::PlayerSlotRecord()
    : texture(0), sprite_004(), string_098(), string_0b4(), input(),
      decks_1ac()
{
    texture.value = 0;
    input_link.manager = &input;
}

} // namespace th105
