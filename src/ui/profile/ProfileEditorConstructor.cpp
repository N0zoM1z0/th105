#include "ProfileMenu.hpp"
#include <stddef.h>

namespace th105 {

ProfileEditor::ProfileEditor()
    : edit_texture(0),
      composition_texture(0)
{
}

typedef char ProfileEditorCTileSize[sizeof(CTile) == 0xa4 ? 1 : -1];
typedef char ProfileEditorSize[sizeof(ProfileEditor) == 0x168 ? 1 : -1];
typedef char ProfileEditorEditTileOffset[
    offsetof(ProfileEditor, edit_tile) == 0x0c ? 1 : -1];
typedef char ProfileEditorCompositionTileOffset[
    offsetof(ProfileEditor, composition_tile) == 0xb0 ? 1 : -1];

} // namespace th105
