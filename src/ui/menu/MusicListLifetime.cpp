#include "MenuMusic.hpp"

namespace th105 {

MusicList::MusicList()
{
    // The target publishes the two inherited CFileList policy words in this
    // order after constructing the two owned string deques.
    label_suffix_bytes = 0;
    label_byte_limit = 0;
}

} // namespace th105
