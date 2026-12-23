#include "ResultMenu.hpp"
#include <stddef.h>

namespace th105 {

ResultList::ResultList()
{
    typedef char RowLayout[offsetof(ResultList, rows) == 0x04 &&
                                   offsetof(ResultList, player_character) == 0xB4 &&
                                   offsetof(ResultList, row_text_copies) == 0xB8 &&
                                   offsetof(ResultList, opponent_characters) == 0xCC &&
                                   offsetof(ResultList, practice_difficulties) == 0xE0 &&
                                   offsetof(ResultList, practice_card_ids) == 0xF4
                               ? 1
                               : -1];

    label_suffix_bytes = 0;
    label_byte_limit = 0;
}

} // namespace th105 // namespace th105
