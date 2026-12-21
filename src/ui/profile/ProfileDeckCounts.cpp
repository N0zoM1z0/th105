#include "ProfileDeckEdit.hpp"

namespace th105 {

void CProfileDeckEdit::import_deck_counts(const ProfileDeckKeyDeque &source)
{
    // The initial count is supplied by the caller, not reset by import.
    draft_counts.clear();

    for (ProfileDeckKeyDeque::const_iterator it = source.begin();
         it != source.end(); ++it) {
        ProfileDeckCountMap::iterator found = draft_counts.find(*it);
        if (found == draft_counts.end()) {
            ++draft_card_count;
            draft_counts.insert(
                std::make_pair(*it, static_cast<signed char>(1)));
        } else if (found->second < MAX_COPIES_PER_CARD) {
            ++draft_card_count;
            ++found->second;
        }
    }
}

void CProfileDeckEdit::export_deck_counts(ProfileDeckKeyDeque *destination)
{
    destination->clear();

    for (ProfileDeckCountMap::iterator it = draft_counts.begin();
         it != draft_counts.end(); ++it) {
        for (int repeat = 0; repeat < it->second && repeat < MAX_COPIES_PER_CARD; ++repeat)
            destination->push_back(it->first);
    }
}

} // namespace th105
