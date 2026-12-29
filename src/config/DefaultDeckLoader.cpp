// Loads the default character decks from CSV.
#include "assets/CsvContext.hpp"
#include "battle/fighter/CharacterStageBgmMaps.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include <deque>
#include <string>
namespace th105 {
std::deque<short> *PlayerSlotRecord::load_default_deck(std::deque<short> *deck, int character)
{
    if (!deck)
        return 0;
    std::string path = "data/csv/" + std::string(character_key_to_name(character)) + "/deck.csv";
    CsvContext reader;
    reader.load(path.c_str());
    deck->clear();
    for (int i = 0; i < 20; ++i)
        deck->push_back(reader.next_int());
    return deck;
}
}
