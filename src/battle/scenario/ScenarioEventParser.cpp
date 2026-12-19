#include "battle/BattlePhaseBlock.hpp"
#include "battle/GameMode.hpp"

// Keep the same checked-deque calls used by the target's Side payload.
template __declspec(noinline) void std::deque<unsigned short>::clear();
template __declspec(noinline) void std::deque<unsigned short>::push_back(const unsigned short &);

namespace th105 {

int __cdecl resolve_scenario_event_name(std::string value);

void BattlePhaseBlock::parse_scenario_event_row_4591d0(void *destination)
{
    MatchSetup::Side &output = *static_cast<MatchSetup::Side *>(destination);
    reader.next_int();
    std::string event_name;
    reader.next_string(event_name);
    output.character_key_00 = resolve_scenario_event_name(
        std::string(event_name, 0, static_cast<unsigned int>(-1)));
    int row_count = reader.next_int();
    reader.advance_row();

    output.deck.clear();
    transition_codes.clear();
    saved_transition_codes.clear();

    if (row_count > 0) {
        int remaining = row_count;
        do {
            {
                int selected = 0;
                for (int column = 0; column < 4; ++column) {
                    if (column == selected_column_590)
                        selected = reader.next_int();
                    else
                        reader.next_int();
                }
                const unsigned short value = static_cast<unsigned short>(selected);
                output.deck.push_back(value);
            }
            int source_value = reader.next_int();
            saved_transition_codes.push_back(source_value);
            reader.advance_row();
        } while (--remaining);
    }

    std::list<int> &source = saved_transition_codes;
    if (&transition_codes != &source) {
        std::list<int>::iterator first = source.begin();
        std::list<int>::iterator last = source.end();
        transition_codes.assign(first, last);
    }
}

} // namespace th105
