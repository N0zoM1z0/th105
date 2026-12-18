#pragma once

#include "battle/spell/SpellData.hpp"

namespace th105 {

// The original reload forwards this to the stateless parser. Deck code
// also uses a one-byte automatic instance of this receiver.
struct ProfileDeckRefreshFacade : SpellCardCsvLoader {
    void clear_common_resources();
    unsigned char reload_common_resources(unsigned char red, unsigned char green,
                                          unsigned char blue);
};

typedef char CommonSpellRefreshSize[sizeof(ProfileDeckRefreshFacade) == 1 ? 1 : -1];
extern ProfileDeckRefreshFacade g_bootstrap_deck_refresh;

} // namespace th105
