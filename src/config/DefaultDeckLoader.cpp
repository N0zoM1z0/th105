// JP1.06a default character deck CSV loader; complete target463-byte body.
#include "assets/CsvContext.hpp"
#include "battle/fighter/CharacterPolicyMaps.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include <deque>
#include <string>
namespace th105 {
std::deque<unsigned short> *PlayerSlotRecord::load_default_deck(std::deque<unsigned short> *deck,int character)
{
 if(!deck)return 0;
 std::string path = "data/csv/" + std::string(character_key_to_name(character)) + "/deck.csv";
 CsvContext reader;
 reader.load(path.c_str());
 deck->clear();
 for(int i=0;i<20;++i)deck->push_back(static_cast<unsigned short>(reader.next_int()));
 return deck;
}
}
