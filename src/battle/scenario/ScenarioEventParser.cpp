#include "battle/BattlePhaseBlock.hpp"

// Keep the same checked-deque calls used by the target's Side payload.
template __declspec(noinline) void std::deque<short>::clear();
template __declspec(noinline) void std::deque<short>::push_back(const short &);

namespace th105 {

int __cdecl resolve_scenario_event_name(std::string value);

void BattlePhaseBlock::read_opponent_row(MatchSetup::Side *destination)
{
    MatchSetup::Side &output = *destination;
    reader.next_int();
    std::string event_name;
    reader.next_string(event_name);
    output.character_key_00 = resolve_scenario_event_name(
        std::string(event_name, 0, static_cast<unsigned int>(-1)));
    int row_count = reader.next_int();
    reader.advance_row();

    output.deck.clear();
    remaining_round_transition_codes.clear();
    initial_round_transition_codes.clear();

    if (row_count > 0) {
        int remaining = row_count;
        do {
            {
                int selected = 0;
                for (int column = 0; column < 4; ++column) {
                    if (column == difficulty)
                        selected = reader.next_int();
                    else
                        reader.next_int();
                }
                const short value = static_cast<short>(selected);
                output.deck.push_back(value);
            }
            int transition_code = reader.next_int();
            initial_round_transition_codes.push_back(transition_code);
            reader.advance_row();
        } while (--remaining);
    }

    std::list<int> &source = initial_round_transition_codes;
    if (&remaining_round_transition_codes != &source) {
        std::list<int>::iterator first = source.begin();
        std::list<int>::iterator last = source.end();
        remaining_round_transition_codes.assign(first, last);
    }
}

} // namespace th105
