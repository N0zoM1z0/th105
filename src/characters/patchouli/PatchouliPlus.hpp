#pragma once

#include "characters/patchouli/PatchouliActions.hpp"

class Patchouli;

namespace th105 {

// Down, back, forward + B or C: the stones of Philosopher's Stone without the
// card. scripts/build-plus.py adds the animations to patchouli.pat.
enum PatchouliStoneAction { PatchouliStonesShort = 595, PatchouliStonesLong = 596 };

enum { StonesShortTicks = 360, StonesLongTicks = 720 };
enum { StonesShortSpirit = 200, StonesLongSpirit = 400 };

// In the order of the skill slots.
enum PatchouliElement {
    ElementFire,
    ElementWater,
    ElementWood,
    ElementMetal,
    ElementEarth,
    ElementCount,
    ElementNone = -1
};

inline int skill_element(short action)
{
    return action >= 500 && action < 590 ? (action - 500) / 20 : ElementNone;
}

// Wood feeds fire, fire makes earth, earth bears metal, metal gathers water,
// water feeds wood.
inline int next_element(int element)
{
    static int const next[ElementCount] = {ElementEarth, ElementWood, ElementFire, ElementWater,
                                           ElementMetal};
    return next[element];
}

enum { ElementChainTicks = 240, ElementChainFull = 5 };

// Skills used in that order get stronger; the fifth becomes a free Royal Flare.
struct ElementChain {
    short ticks; // left for the next link
    short age;   // of the current skill
    signed char element;
    signed char links;
    bool flare_ready;
    bool flare_running;

    void reset()
    {
        ticks = 0;
        age = 0;
        element = ElementNone;
        links = 0;
        flare_ready = false;
        flare_running = false;
    }

    void add(int next)
    {
        links = ticks > 0 && next_element(element) == next ? links + 1 : 1;
        element = next;
        ticks = ElementChainTicks;
        age = 0;
        if (links == ElementChainFull)
            flare_ready = true;
    }

    bool boosts(short action) const { return links > 1 && skill_element(action) == element; }
};

// Both by Character::player_index. Every shot draws one element for its bullets.
extern ElementChain g_element_chains[2];
extern signed char g_shot_elements[2];

void begin_element_action(Patchouli &patchouli);
// Before anything else of a frame, then again when time is not stopped for her.
void watch_element_chain(Patchouli &patchouli);
void advance_element_chain(Patchouli &patchouli);
// True while the current skill may be cut short by the next element.
bool open_element_cancel(Patchouli &patchouli);
bool start_stones_command(Patchouli &patchouli, short window);

} // namespace th105
