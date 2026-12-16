#include "BattlePhaseBlock.hpp"
#include "GameMode.hpp"

// Keep the same checked-deque calls used by the target's Side payload.
template __declspec(noinline) void std::deque<unsigned short>::clear();
template __declspec(noinline) void std::deque<unsigned short>::push_back(const unsigned short &);

namespace th105 {

int __cdecl resolve_scenario_event_name(String28 value);

void BattlePhaseBlock::parse_scenario_event_row_4591d0(void *destination)
{
    MatchSetup::Side &output = *static_cast<MatchSetup::Side *>(destination);
    reader_038.next_int();
    String28 event_name;
    reader_038.next_string(&event_name);
    output.character_key_00 = resolve_scenario_event_name(
        String28(event_name, 0, static_cast<unsigned int>(-1)));
    int row_count = reader_038.next_int();
    reader_038.advance_row();

    output.deck_08.clear();
    destination_values_5a4.clear();
    source_values_598.clear();

    if (row_count > 0) {
        int remaining = row_count;
        do {
            {
                int selected = 0;
                for (int column = 0; column < 4; ++column) {
                    if (column == selected_column_590)
                        selected = reader_038.next_int();
                    else
                        reader_038.next_int();
                }
                const unsigned short value = static_cast<unsigned short>(selected);
                output.deck_08.push_back(value);
            }
            int source_value = reader_038.next_int();
            source_values_598.push_back(source_value);
            reader_038.advance_row();
        } while (--remaining);
    }

    std::list<int> &source = source_values_598;
    if (&destination_values_5a4 != &source) {
        std::list<int>::iterator first = source.begin();
        std::list<int>::iterator last = source.end();
        destination_values_5a4.assign(first, last);
    }
}

} // namespace th105
