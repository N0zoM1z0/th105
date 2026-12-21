#include "PlayerSlotRecord.hpp"

namespace th105 {

PlayerSlotRecord::PlayerSlotRecord()
    : texture(0), sprite_004(), profile_filename(), display_name(), input(),
      decks_1ac()
{
    texture.value = 0;
    input_link.manager = &input;
}

} // namespace th105
