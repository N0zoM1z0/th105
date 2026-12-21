#include "PlayerSlotRecord.hpp"

namespace th105 {

PlayerSlotRecord::PlayerSlotRecord()
    : name_texture(0), name_sprite(), profile_filename(), display_name(), input(),
      saved_decks()
{
    name_texture.value = 0;
    input_link.manager = &input;
}

} // namespace th105
