// JP1.06a deck category selection. Native callable1375 bytes; full owned
// COFF1396 including alignment and five-way table is independently equal.
#include <map>
#include "ui/design/DesignObjects.hpp"
#include <deque>
#include "battle/spell/SpellData.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "input/InputManager.hpp"
#include "ProfileDeckEdit.hpp"
#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/menu/MenuCursorBindings.cpp"
#endif
extern "C" th105::CInputManager *g_active_menu_input;
namespace th105 {
void CProfileDeckEdit::select_filter(signed char page)
{
    for (ProfileDeckCountMap::iterator it = draft_counts.begin(); it != draft_counts.end();) {
        if (it->second == 0)
            it = draft_counts.erase(it);
        else
            ++it;
    }
    if (objects[FIRST_FILTER_MARK_SLOT + filter_page])
        objects[FIRST_FILTER_MARK_SLOT + filter_page]->enabled = false;

    switch (page) {
    case FILTER_ALL_CARDS:
        filtered_cards.clear();
        for (SpellRecordMap::iterator it = common_tree->begin(); it != common_tree->end(); ++it)
            filtered_cards.push_back(it);
        for (SpellRecordMap::iterator it = local_tree->begin(); it != local_tree->end(); ++it)
            filtered_cards.push_back(it);
        break;
    case FILTER_SYSTEM_CARDS:
        filtered_cards.clear();
        for (SpellRecordMap::iterator it = common_tree->begin(); it != common_tree->end(); ++it)
            filtered_cards.push_back(it);
        break;
    case FILTER_SKILL_CARDS:
        filtered_cards.clear();
        for (SpellRecordMap::iterator it = local_tree->begin(); it != local_tree->end(); ++it)
            if (it->second.kind == SPELL_RECORD_SKILL_CARD)
                filtered_cards.push_back(it);
        break;
    case FILTER_SPELL_CARDS:
        filtered_cards.clear();
        for (SpellRecordMap::iterator it = local_tree->begin(); it != local_tree->end(); ++it)
            if (it->second.kind == SPELL_RECORD_SPELL_CARD)
                filtered_cards.push_back(it);
        break;
    case FILTER_DECK_CONTENTS:
        if (draft_counts.empty()) {
            if (filter_page == FILTER_ALL_CARDS)
                select_filter(FILTER_SPELL_CARDS);
            else
                select_filter(FILTER_ALL_CARDS);
            return;
        }
        filtered_cards.clear();
        for (SpellRecordMap::iterator it = common_tree->begin(); it != common_tree->end(); ++it)
            if (draft_counts.find(static_cast<short>(it->first)) != draft_counts.end())
                filtered_cards.push_back(it);
        for (SpellRecordMap::iterator it = local_tree->begin(); it != local_tree->end(); ++it)
            if (draft_counts.find(static_cast<short>(it->first)) != draft_counts.end())
                filtered_cards.push_back(it);
        break;
    }

    filter_page = page;
    if (objects[FIRST_FILTER_MARK_SLOT + filter_page])
        objects[FIRST_FILTER_MARK_SLOT + filter_page]->enabled = true;
    card_list_cursor.bind_vertical(g_active_menu_input, filtered_cards.size(), CARD_LIST_PAGE_ROWS);
    if (available_count_for_index(card_list_cursor.selection)) {
        show_record(&filtered_cards[card_list_cursor.selection]->second);
    } else {
        objects[17]->enabled = false;
        objects[5]->enabled = false;
        objects[6]->enabled = false;
        objects[12]->enabled = false;
        objects[13]->enabled = false;
        objects[14]->enabled = false;
        objects[15]->enabled = false;
        objects[16]->enabled = false;
    }
}
}
