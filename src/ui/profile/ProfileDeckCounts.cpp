#include "ProfileDeckEdit.hpp"

namespace th105 {

void CProfileDeckEdit::import_deck_counts(const ProfileDeckKeyDeque &source)
{
    counts.clear();

    for (ProfileDeckKeyDeque::const_iterator it = source.begin();
         it != source.end(); ++it) {
        ProfileDeckCountMap::iterator found = counts.find(*it);
        if (found == counts.end()) {
            ++total;
            counts.insert(
                std::make_pair(*it, static_cast<signed char>(1)));
        } else if (found->second < 4) {
            ++total;
            ++found->second;
        }
    }
}

void CProfileDeckEdit::export_deck_counts(ProfileDeckKeyDeque *destination)
{
    destination->clear();

    for (ProfileDeckCountMap::iterator it = counts.begin();
         it != counts.end(); ++it) {
        for (int repeat = 0; repeat < it->second && repeat < 4; ++repeat)
            destination->push_back(it->first);
    }
}

} // namespace th105
