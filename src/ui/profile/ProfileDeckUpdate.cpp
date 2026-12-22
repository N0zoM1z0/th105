#include "input/InputButtonIndex.hpp"
#include "PlayerSlotRecord.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ProfileDeckEdit.hpp"
#include "input/InputManager.hpp"
#include <map>
#include "input/DirectInputScanCodes.hpp"

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

bool CProfileDeckEdit::update()
{
    for (int i = 0; i < 4; ++i) {
        guides[i].update();
        guides[i].visible = false;
    }
    if (result_open) {
        guides[3].visible = true;
        if (update_profile_confirmation())
            result_open = 0;
        return true;
    }
    if (save_prompt_open) {
        guides[2].visible = true;
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
            save_prompt_open = 0;
            return true;
        case MESSAGE_FIRST_CHOICE:
            if (draft_card_count != REQUIRED_DECK_CARDS) {
                show_profile_result("\x83\x66\x83\x62\x83\x4c\x82\xaa\x32\x30\x96\x87\x82\xc5\x82"
                                    "\xcd\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1");
                result_open = 1;
                save_prompt_open = 0;
                return true;
            }
            export_deck_counts(edited_profile->saved_deck(0, character_id));
            edited_profile->save_to_profile(0);
            return false;
        case MESSAGE_SECOND_CHOICE:
            return false;
        default:
            return true;
        }
    }
    ProfileDeckCountMap::iterator count = draft_counts.find(
        static_cast<short>(static_cast<unsigned short>(filtered_cards[card_list_cursor.selection]->first)));
    if (g_active_menu_input->hold.buttons[InputButtonA] == 1) {
        if (available_count_for_index(card_list_cursor.selection)) {
            dispatch_indexed_event(SystemSoundConfirm);
            editing_card_count = !editing_card_count;
        } else if (count != draft_counts.end() && count->second) {
            dispatch_indexed_event(SystemSoundConfirm);
            editing_card_count = !editing_card_count;
        }
    } else if (g_active_menu_input->hold.buttons[InputButtonB] == 1 || is_menu_initial_press(ScanEscape, 0, 0, 0)) {
        dispatch_indexed_event(SystemSoundCancel);
        if (editing_card_count)
            editing_card_count = 0;
        else {
            show_profile_message("\x8d\x5c\x92\x7a\x82\xf0\x8f\x49\x97\xb9\x82\xb5\x82\xdc\x82\xb7"
                                 "\x81\x42\x95\xd2\x8f\x57\x93\xe0\x97\x65\x82\xf0\x83\x5a\x81\x5b"
                                 "\x83\x75\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48",
                                 false);
            save_prompt_open = 1;
        }
    }
    if (editing_card_count) {
        guides[1].visible = true;
        if (g_active_menu_input->hold.horizontal == 1 || g_active_menu_input->hold.vertical == -1) {
            dispatch_indexed_event(SystemSoundCursor);
            if (count == draft_counts.end()) {
                draft_counts.insert(std::make_pair(
                    static_cast<short>(filtered_cards[card_list_cursor.selection]->first), static_cast<signed char>(0)));
                count = draft_counts.find(static_cast<short>(static_cast<unsigned short>(
                    filtered_cards[card_list_cursor.selection]->first)));
            }
            if (count->second < available_count_for_index(card_list_cursor.selection) && count->second < MAX_COPIES_PER_CARD) {
                ++count->second;
                ++draft_card_count;
            }
        } else if (g_active_menu_input->hold.horizontal == -1 || g_active_menu_input->hold.vertical == 1) {
            dispatch_indexed_event(SystemSoundCursor);
            if (count != draft_counts.end() && count->second > 0) {
                --count->second;
                --draft_card_count;
            }
        }
    } else {
        if (is_menu_initial_press(CLEAR_DRAFT_SCAN_CODE, 0, 0, 0)) {
            for (ProfileDeckCountMap::iterator item = draft_counts.begin(); item != draft_counts.end(); ++item)
                item->second = 0;
            draft_card_count = 0;
            dispatch_indexed_event(SystemSoundCancel);
        }
        guides[0].visible = true;
        if (card_list_cursor.update()) {
            if (available_count_for_index(card_list_cursor.selection))
                show_record(&filtered_cards[card_list_cursor.selection]->second);
            else {
                objects[17]->enabled = false;
                objects[5]->enabled = false;
                objects[6]->enabled = false;
                objects[12]->enabled = false;
                objects[13]->enabled = false;
                objects[14]->enabled = false;
                objects[15]->enabled = false;
                objects[16]->enabled = false;
            }
            dispatch_indexed_event(SystemSoundCursor);
        }
        if (filter_cursor.update()) {
            select_filter(static_cast<signed char>(filter_cursor.selection));
            filter_cursor.selection = filter_page;
            dispatch_indexed_event(SystemSoundCursor);
        }
    }
    return true;
}
} // namespace th105
