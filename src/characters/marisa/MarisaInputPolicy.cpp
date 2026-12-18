#include "characters/marisa/MarisaInputPolicy.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
namespace th105 {
#define FIELD(type, offset) (*reinterpret_cast<type *>(reinterpret_cast<unsigned char *>(this) + offset))
#define I(offset) FIELD(int, offset)
#define U(offset) FIELD(unsigned, offset)
#define S(offset) FIELD(short, offset)
#define C(offset) FIELD(signed char, offset)
#define B(offset) FIELD(unsigned char, offset)
#define F(offset) FIELD(float, offset)
#define FRONT ((*reinterpret_cast<std::deque<FighterSequenceSlot> *>(reinterpret_cast<unsigned char *>(this) + 0x55C))[0].record_id_00)
#define SURFACE (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) != 0)
#define PERMITTED ((S(0x13C) > 299 && I(0x180) != 0 && I(0x180) != 3) || S(0x13C) < 300)
#define OVERRIDE(flag) (S(0x13C) >= 500 && S(0x13C) <= 599 && B(flag) == 0)
#define COMMAND_OK(key, flag) (window <= command_window(key) || OVERRIDE(flag))
#define INPUT_SNAPSHOT (reinterpret_cast<Character *>(this)->previous_input)
#define UP (I(0x6B8) > 0 || INPUT_SNAPSHOT.vertical > 0)
#define FORWARD (I(0x6B4) * C(0x104) > 0 || INPUT_SNAPSHOT.horizontal * C(0x104) > 0)
#define DISPATCH(key, flag) { B(flag) = 1; pack_input(); if (window >= 10) B(0x491) |= 8; set_action(key); F(0x12C) = 0.0f; return; }
#define ACTION_MODE(key, extra) { set_action(key); if (S(0x7A6) > 0) set_action(extra); reinterpret_cast<Character *>(this)->reset_input_snapshot(); return; }
#define ACTION(key) { set_action(key); reinterpret_cast<Character *>(this)->reset_input_snapshot(); return; }
void MarisaInputPolicyView::dispatch_input()
{
    short const window = *reinterpret_cast<short *>(FIELD(unsigned char *, 0x15C) + 0x12);
    unsigned const flags = *reinterpret_cast<unsigned *>(FIELD(unsigned char *, 0x158) + 0x4C);
    unsigned const primary = flags & 0x20;
    unsigned const secondary = flags & 0x200000;
    if (I(0x6CC) == 1 && S(0x13C) <= 599) {
        I(0x6CC) = 4;
        pop_sequence();
        return;
    }
    if (primary || secondary) {
        if (U(0x728) >= 700 && U(0x728) < 800) {
            set_action(static_cast<unsigned short>(U(0x728)));
            pack_input();
            return;
        }
    }
    if (primary || secondary) {
        if (SURFACE) {
            if (secondary && window >= 10 && gate493ac0()) return;
            if (gate493b40()) return;
            if (gate493d90(window, secondary)) return;
            if (gate493f90(window, secondary)) return;
        } else {
            if (gate493c50()) return;
            int const count = (I(0x4B8) == 10) + 2;
            if (gate4940e0(window, secondary, count, 2)) return;
            if (gate4941d0(window, secondary, count, 2)) return;
            if (gate4942c0(window, secondary, count)) return;
        }
    }
    if (!primary) return;
    if (S(0x4B0) == 0) {
        if (SURFACE) {
            if (((U(0x6D0) > 0 && U(0x6D0) < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[5]) > 0) && front_ready(0)) {
                if (gate494450(window)) return;
                if (window <= 100 && FRONT >= 200 && FRONT <= 299 && PERMITTED) {
                    switch (FRONT) {
                    case 200: finalize_command(600, window); return;
                    case 201: finalize_command(601, window); return;
                    case 202: finalize_command(602, window); return;
                    case 203: finalize_command(603, window); return;
                    case 204: finalize_command(604, window); return;
                    case 205: finalize_command(605, window); return;
                    case 206: finalize_command(606, window); return;
                    case 207: finalize_command(607, window); return;
                    case 208: finalize_command(608, window); return;
                    case 209: finalize_command(609, window); return;
                    case 210: finalize_command(610, window); return;
                    case 211: finalize_command(611, window); return;
                    case 212: finalize_command(612, window); return;
                    case 213: finalize_command(613, window); return;
                    case 214: finalize_command(614, window); return;
                    case 215: finalize_command(615, window); return;
                    case 216: finalize_command(616, window); return;
                    case 217: finalize_command(617, window); return;
                    case 218: finalize_command(618, window); return;
                    case 219: finalize_command(619, window); return;
                    }
                }
            }
            if (S(0x482) >= 200 && PERMITTED) {
                if (U(0x728) & 0x400) {
                    if (C(0x60D) >= 1 && COMMAND_OK(531, 0x755)) DISPATCH(531, 0x755);
                    if (C(0x609) >= 1 && COMMAND_OK(526, 0x755)) DISPATCH(526, 0x755);
                    if (COMMAND_OK(521, 0x755)) DISPATCH(521, 0x755);
                }
                if (U(0x728) & 0x200) {
                    if (C(0x60D) >= 1 && COMMAND_OK(530, 0x755)) DISPATCH(530, 0x755);
                    if (C(0x609) >= 1 && COMMAND_OK(525, 0x755)) DISPATCH(525, 0x755);
                    if (COMMAND_OK(520, 0x755)) DISPATCH(520, 0x755);
                }
                if (U(0x728) & 4) {
                    if (C(0x60F) >= 1 && COMMAND_OK(571, 0x757)) DISPATCH(571, 0x757);
                    if (C(0x60B) >= 1 && COMMAND_OK(566, 0x757)) DISPATCH(566, 0x757);
                    if (COMMAND_OK(561, 0x757)) DISPATCH(561, 0x757);
                }
                if (U(0x728) & 2) {
                    if (C(0x60F) >= 1 && COMMAND_OK(570, 0x757)) DISPATCH(570, 0x757);
                    if (C(0x60B) >= 1 && COMMAND_OK(565, 0x757)) DISPATCH(565, 0x757);
                    if (COMMAND_OK(560, 0x757)) DISPATCH(560, 0x757);
                }
                if (U(0x728) & 0x40) {
                    if (C(0x60C) >= 1 && COMMAND_OK(510, 0x754)) DISPATCH(510, 0x754);
                    if (C(0x608) >= 1 && COMMAND_OK(506, 0x754)) DISPATCH(506, 0x754);
                    if (COMMAND_OK(500, 0x754)) DISPATCH(500, 0x754);
                }
                if (U(0x728) & 0x20) {
                    if (C(0x60C) >= 1 && COMMAND_OK(510, 0x754)) DISPATCH(510, 0x754);
                    if (C(0x608) >= 1 && COMMAND_OK(505, 0x754)) DISPATCH(505, 0x754);
                    if (COMMAND_OK(500, 0x754)) DISPATCH(500, 0x754);
                }
                if (U(0x728) & 0x40000000) {
                    if (C(0x60E) >= 1 && COMMAND_OK(551, 0x756)) DISPATCH(551, 0x756);
                    if (C(0x60A) >= 1 && COMMAND_OK(545, 0x756)) DISPATCH(545, 0x756);
                    if (COMMAND_OK(541, 0x756)) DISPATCH(541, 0x756);
                }
                if (U(0x728) & 0x20000000) {
                    if (C(0x60E) >= 1 && COMMAND_OK(550, 0x756)) DISPATCH(550, 0x756);
                    if (C(0x60A) >= 1 && COMMAND_OK(545, 0x756)) DISPATCH(545, 0x756);
                    if (COMMAND_OK(540, 0x756)) DISPATCH(540, 0x756);
                }
            }
        } else {
            if (((U(0x6D0) > 0 && U(0x6D0) < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[5]) > 0) && front_ready(0)
                && window <= 100 && FRONT >= 200 && FRONT <= 299 && PERMITTED) {
                switch (FRONT) {
                case 203: finalize_command(603, window); return;
                case 205: finalize_command(605, window); return;
                case 207: finalize_command(607, window); return;
                case 208: finalize_command(658, window); return;
                }
            }
            if (S(0x482) >= 200 && PERMITTED) {
                if (U(0x728) & 4) {
                    if (C(0x60F) >= 1 && COMMAND_OK(573, 0x757)) DISPATCH(573, 0x757);
                    if (C(0x60B) >= 1 && COMMAND_OK(568, 0x757)) DISPATCH(568, 0x757);
                    if (COMMAND_OK(563, 0x757)) DISPATCH(563, 0x757);
                }
                if (U(0x728) & 2) {
                    if (C(0x60F) >= 1 && COMMAND_OK(572, 0x757)) DISPATCH(572, 0x757);
                    if (C(0x60B) >= 1 && COMMAND_OK(567, 0x757)) DISPATCH(567, 0x757);
                    if (COMMAND_OK(562, 0x757)) DISPATCH(562, 0x757);
                }
                if (U(0x728) & 0x40) {
                    if (C(0x60C) >= 1 && COMMAND_OK(512, 0x754)) DISPATCH(512, 0x754);
                    if (C(0x608) >= 1 && COMMAND_OK(506, 0x754)) DISPATCH(506, 0x754);
                    if (COMMAND_OK(500, 0x754)) DISPATCH(500, 0x754);
                }
                if (U(0x728) & 0x20) {
                    if (C(0x60C) >= 1 && COMMAND_OK(512, 0x754)) DISPATCH(512, 0x754);
                    if (C(0x608) >= 1 && COMMAND_OK(505, 0x754)) DISPATCH(505, 0x754);
                    if (COMMAND_OK(500, 0x754)) DISPATCH(500, 0x754);
                }
                if ((U(0x728) & 0x40000000) && C(0x60A) == 0 && C(0x60E) == 0 && COMMAND_OK(542, 0x756)) DISPATCH(542, 0x756);
                if ((U(0x728) & 0x20000000) && C(0x60A) == 0 && C(0x60E) == 0 && COMMAND_OK(542, 0x756)) DISPATCH(542, 0x756);
            }
        }
    }

    if (I(0x4B8) != 5 && ((U(0x6F4) > 0 && U(0x6F4) < 3) || I(0x6BC) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[0]) > 0)) {
        if (SURFACE) {
            if (S(0x13C) == 200 && I(0x6B8) == 0 && FORWARD && window <= command_window(305)) ACTION(305);
            if (PERMITTED) {
                if (UP && FORWARD && window <= command_window(304)) ACTION(304);
                if (UP && window <= command_window(303)) ACTION(303);
                if (I(0x6B8) == 0 && FORWARD && window <= command_window(302)) ACTION(302);
            }
            if (I(0x180) != 0 && I(0x180) != 3) {
                if (S(0x13C) == 321) ACTION(322);
                if (S(0x13C) == 320) ACTION(321);
                if (S(0x13C) == 300) ACTION(320);
            }
            float const delta = F(0xEC) - *reinterpret_cast<float *>(FIELD(unsigned char *, 0x170) + 0xEC);
            float const distance = static_cast<float>(std::fabs(delta));
            if (distance > 90.0f && window <= command_window(301) && PERMITTED) ACTION(301);
            if (window <= command_window(300) && PERMITTED) ACTION(300);
        } else {
            if (PERMITTED) {
                if ((I(0x6B8) < 0 || INPUT_SNAPSHOT.vertical < 0) && I(0x6B4) == 0
                    && window <= command_window(309)) ACTION(309);
                if (UP && FORWARD && window <= command_window(308)) ACTION(308);
                if (UP && window <= command_window(308)) ACTION(308);
                if (I(0x6B8) == 0 && FORWARD && window <= command_window(307)) ACTION(307);
                if (window <= command_window(306) && PERMITTED) ACTION(306);
            }
        }
    }
    if ((U(0x6F8) > 0 && U(0x6F8) < 3) || I(0x6C0) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[1]) > 0) {
        if (SURFACE) {
            if (S(0x13C) == 200 && I(0x4B8) != 5 && I(0x6B8) == 0 && FORWARD) ACTION(408);
            if (PERMITTED) {
                if (UP && FORWARD && S(0x482) >= 200 && window <= command_window(402)) ACTION_MODE(402, 421);
                if (UP && S(0x482) >= 200 && window <= command_window(402)) ACTION_MODE(402, 421);
                if (I(0x6B8) == 0 && FORWARD) {
                    if (S(0x482) < 200) goto group6fc;
                    if (window <= command_window(401)) ACTION_MODE(401, 420);
                }
                if (S(0x482) >= 200 && window <= command_window(400) && PERMITTED) ACTION_MODE(400, 420);
            }
        } else {
            if (PERMITTED) {
                if (UP) {
                    if (S(0x482) < 200) goto group6fc;
                    if (window <= command_window(406)) ACTION_MODE(406, 422);
                }
                if (S(0x482) >= 200 && window <= command_window(404) && PERMITTED) ACTION_MODE(404, 422);
            }
        }
    }
    group6fc:
    if ((U(0x6FC) > 0 && U(0x6FC) < 3) || I(0x6C4) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[2]) > 0) {
        if (SURFACE) {
            if (S(0x13C) == 200 && I(0x4B8) != 5 && I(0x6B8) == 0 && FORWARD) ACTION(418);
            if (!PERMITTED) return;
            if (UP && FORWARD && S(0x482) >= 200 && window <= command_window(412)) {
                if (S(0x7A6) > 0) set_action(431);
                else set_action(412);
                reinterpret_cast<Character *>(this)->reset_input_snapshot();
                return;
            }
            if (UP && S(0x482) >= 200 && window <= command_window(412)) {
                if (S(0x7A6) > 0) set_action(431);
                else set_action(412);
                reinterpret_cast<Character *>(this)->reset_input_snapshot();
                return;
            }
            if (I(0x6B8) == 0 && FORWARD) {
                if (S(0x482) < 200) return;
                if (window <= command_window(411)) {
                    if (S(0x7A6) > 0) ACTION(430);
                    ACTION(411);
                }
            }
            if (S(0x482) >= 200 && window <= command_window(410) && PERMITTED) {
                if (S(0x7A6) > 0) ACTION(430);
                ACTION(410);
            }
        } else {
            if (PERMITTED) {
                if (I(0x6B8) <= 0) {
                    if (FORWARD && S(0x482) >= 200 && window <= command_window(415)) {
                        if (S(0x7A6) > 0) ACTION(432);
                        ACTION(415);
                    }
                    if (I(0x6B8) <= 0) goto fallback414;
                }
                if (S(0x482) < 200) return;
                if (window <= command_window(416)) {
                    if (S(0x7A6) > 0) ACTION(432);
                    ACTION(416);
                }
            }
            fallback414:
            if (S(0x482) >= 200 && window <= command_window(414) && PERMITTED) {
                if (S(0x7A6) > 0) ACTION(432);
                ACTION(414);
            }
        }
    }
}
#undef ACTION
#undef ACTION_MODE
#undef DISPATCH
#undef FORWARD
#undef UP
#undef COMMAND_OK
#undef OVERRIDE
#undef PERMITTED
#undef SURFACE
#undef FRONT
#undef F
#undef B
#undef C
#undef S
#undef U
#undef I
#undef FIELD
}
