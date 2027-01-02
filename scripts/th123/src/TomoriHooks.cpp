// Tomori in th123: a fighter of Komachi's class whose actions are her own. She is
// number 22, one past the last of th123, so the places that index a fixed
// table by the fighter's number are led here or to longer tables.
#include "battle/collision/Collision.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/InputPolicyMacros.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/tomori/Tomori.hpp"
#include "characters/tomori/TomoriObject.hpp"
#include "input/InputButtonIndex.hpp"
#include "th123/ObjectFields.hpp"

#include <string.h>

using namespace th105;

struct Roster {
    unsigned char before_fighters[0x28];
    CharacterEx *fighters[2];
};
struct Select {
    unsigned char before_cells[0x94];
    int cell_count;
    unsigned char before_width[0x1E48 - 0x98];
    float cell_width;
};
struct PlayerRecord;
struct ScoreRecord;
struct Deck { // a std::deque<short>; all zero is an empty one
    void *words[5];
};

// th123's own functions; the addresses are in symbols.py.
void *__cdecl allocate(unsigned size);
void __fastcall construct_komachi(CharacterEx *self, int, void const *setup);
void __fastcall load_fighter_resources(CharacterEx *self);
void __stdcall load_default_deck(Deck *deck, int character);
void __fastcall assign_deck(Deck *to, int, Deck const *from);
void __fastcall learn_skill_card(CharacterEx *self);
void __fastcall weather_after_skill(CharacterEx *self);
void __fastcall weather_after_card(CharacterEx *self);
void __fastcall spend_hand_card(Character *self, int, int index, int outcome, int source_token);
void __fastcall original_komachi_object_update_action(KomachiObject *self);
void __fastcall original_komachi_object_finalize_action(KomachiObject *self);
void __fastcall original_select_enter(Select *self);
void __fastcall original_create_fighter(Roster *self, int, int slot, int const *setup);
char const *__cdecl original_character_name(int character);
Deck *__fastcall original_saved_deck(PlayerRecord *self, int, Deck *copy_to, int character,
                                     signed char number);
int __fastcall original_record_cards(ScoreRecord *self, int, int character, void *deck);
int __fastcall original_record_cards_of_loser(ScoreRecord *self, int, int character, void *deck);

// Komachi's table with Tomori's functions, filled in by build-th123.py.
extern void const *g_tomori_vtable[32];
void const *g_tomori_vtable[32] = {&g_tomori_vtable};
// The order of the cells, and last the number that stands for a random choice.
extern int const g_select_characters[22];
int const g_select_characters[22] = {9,  8,  7,  6,  5,  4,  3,  2,  1,  0,  15,
                                     16, 17, 18, 19, 10, 11, 12, 13, 14, CharacterTomori, 20};

// --- Her own functions -------------------------------------------------------------

// As each start of a skill in th123: more skills in one string cost less.
void start_string_skill(CharacterEx &fighter, unsigned char &cancel_blocked)
{
    if (!cancel_blocked)
        ++*reinterpret_cast<int *>(reinterpret_cast<char *>(&fighter) + 0x4C8);
    cancel_blocked = 1;
    fighter.rotation_z = 0.0f;
    weather_after_skill(&fighter);
}

void Character::use_hand_card(signed char index, int outcome, int source_token)
{
    spend_hand_card(this, 0, index, outcome, source_token);
    weather_after_card(static_cast<CharacterEx *>(this));
}

void __fastcall hook_tomori_choose_input_action(Tomori *self)
{
    // With a direction th123 only learns a skill card; without one it is used at once.
    static short const actions[4] = {TomoriFox, TomoriBird, TomoriSetLamp, TomoriSwap};
    short const current_action = self->current_action;
    AttackObjectState const &attack_state = self->attack_state;
    short const window = attack_state.sequence_block->input_window_or_clash_rank;
    bool const asked = (self->input_bc > 0 && self->input_bc < 3) ||
                       self->previous_input.buttons[InputButtonBC] > 0;
    if (asked && self->input_horizontal == 0 && self->input_vertical == 0 && window <= 50 &&
        (attack_state.collision_frame->state_flags & PatAllowFighterAttackInput) &&
        self->skill_and_card_lock_frames == 0 && is_y_at_or_below_stage_surface(self) &&
        CANCEL_BY_HIT_ALLOWED && self->can_afford_hand_card(0)) {
        int const skill = self->hand[0].record_id - 100;
        if (skill >= 0 && skill < 4) {
            unsigned char *const blocked[4] = {
                &self->skill_cancel_blocked_0, &self->skill_cancel_blocked_1,
                &self->skill_cancel_blocked_3, &self->skill_cancel_blocked_2};
            start_string_skill(*self, *blocked[skill]);
            learn_skill_card(self);
            if (window >= ComboCancelWindowThreshold)
                self->combo_modifiers |= ComboSkillCancel;
            self->set_action(actions[skill]);
            reset_input_history(self);
            return;
        }
    }
    self->Tomori::choose_input_action();
}

void __fastcall hook_komachi_object_update_action(KomachiObject *self)
{
    if (self->owner_character->character_key == CharacterTomori)
        reinterpret_cast<TomoriObject *>(self)->TomoriObject::update_action();
    else
        original_komachi_object_update_action(self);
}

void __fastcall hook_komachi_object_finalize_action(KomachiObject *self)
{
    reset_new_fields(self);
    if (self->owner_character->character_key == CharacterTomori)
        reinterpret_cast<TomoriObject *>(self)->TomoriObject::finalize_action();
    else
        original_komachi_object_finalize_action(self);
}

// --- Her place in the game ------------------------------------------------------------

void __fastcall hook_create_fighter(Roster *self, int, int slot, int const *setup)
{
    if (*setup != CharacterTomori) {
        original_create_fighter(self, 0, slot, setup);
        return;
    }
    CharacterEx *const fighter = static_cast<CharacterEx *>(allocate(sizeof(Tomori)));
    memset(fighter, 0, sizeof(Tomori));
    construct_komachi(fighter, 0, setup);
    *reinterpret_cast<void const **>(fighter) = g_tomori_vtable;
    load_fighter_resources(fighter);
    self->fighters[slot] = fighter;
}

char const *__cdecl hook_character_name(int character)
{
    return character == CharacterTomori ? "tomori" : original_character_name(character);
}

// Profiles have no decks for her, so she always has the one of her data.
Deck *__fastcall hook_saved_deck(PlayerRecord *self, int, Deck *copy_to, int character,
                                 signed char number)
{
    if (character != CharacterTomori)
        return original_saved_deck(self, 0, copy_to, character, number);
    static Deck deck;
    if (!deck.words[4])
        load_default_deck(&deck, character);
    if (copy_to)
        assign_deck(copy_to, 0, &deck);
    return &deck;
}

// The score file counts the cards seen of the twenty fighters.
int __fastcall hook_record_cards(ScoreRecord *self, int, int character, void *deck)
{
    return character < 20 ? original_record_cards(self, 0, character, deck) : 1;
}

int __fastcall hook_record_cards_of_loser(ScoreRecord *self, int, int character, void *deck)
{
    return character < 20 ? original_record_cards_of_loser(self, 0, character, deck) : 1;
}

void *__cdecl hook_allocate_select(unsigned size)
{
    void *const select = allocate(size);
    return select ? memset(select, 0, size) : 0;
}

void __fastcall hook_select_enter(Select *self)
{
    // Twenty cells of 32 pixels filled the screen; one more needs them closer.
    self->cell_width = 640.0f / self->cell_count;
    (&self->cell_width)[1] = 0.0f;
    original_select_enter(self);
}
