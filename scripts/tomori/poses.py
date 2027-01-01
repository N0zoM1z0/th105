"""Every body pose of Kagenui Tomori, as key poses the renderer blends.

GROUPS: name -> (number of sprites, {index: key pose}, looping). Names below
"attack" follow the sprite names of the fighter whose .pat supplies the common
actions, so a sprite takes the place of the one with the same name.
"""
from puppet import DEFAULT, blend, pose

STAND = pose(hip=(0, 42.6), lean=-3, head=1, fore=(9.5, 5.0), rear=(-8.5, 15.0), front=(7, 0, 0), back=(-6.5, 0, -7),
             hair=-3, sway=-2, sleeve=-3)
STAND_IN = pose(STAND, hip=(0.4, 41.7), lean=-1.5, head=3, fore=(9.0, 6.4), rear=(-8.0, 16.0), hair=-7, sway=3, sleeve=4, curl=-4)
CROUCH = pose(hip=(-1, 24.5), lean=17, head=4, front=(9, 0, 0), back=(-10, 0, -38), fore=(11, 10), rear=(4, 15),
              hair=-10, sway=4, flare=1.5, sleeve=4)
WALK = pose(STAND, lean=3, head=3, hip=(0, 42), hair=-14, sway=-8)
GUARD_LEAN = pose(STAND, lean=-7, head=6, hip=(-1, 41), fore=(12, -2), rear=(5, 4))
SQUAT = pose(STAND, hip=(0, 31), lean=14, head=6, fore=(3, 18), rear=(-9, 15), hair=14, sway=8, sleeve=20)
RISE = pose(hip=(0, 56), lean=-2, head=-7, front=(6, 16, -35), back=(-5, 9, -55), fore=(-6, 15), rear=(-12, 11), hair=4,
            curl=-5, flare=-1, sway=2, sleeve=-10)
APEX = pose(hip=(0, 55), lean=5, head=3, front=(10, 25, -12), back=(-7, 12, -48), fore=(14, 7), rear=(-14, 6), hair=-26,
            curl=-10, flare=5, sway=-12, sleeve=-14)
FALL = pose(hip=(0, 56), lean=4, head=7, front=(8, 20, -20), back=(-8, 10, -50), fore=(14, -4), rear=(-14, -3), hair=-58,
            curl=-26, flare=9, sway=-20, sleeve=-55)
FALL_B = pose(FALL, fore=(14, -6), rear=(-14, -6), hair=-66, curl=-20, flare=10.5, sleeve=-66)
TUCK = pose(hip=(0, 50), lean=26, head=22, front=(9, 24, -20), back=(4, 20, -45), fore=(13, 9), rear=(9, 12), hair=-30,
            curl=-18, flare=3, sleeve=-20)
DASH = pose(hip=(-4, 34), lean=48, head=12, front=(13, 7, -25), back=(-28, 9, -62), fore=(-14, 8), rear=(-16, 3), hair=-62,
            curl=-8, flare=3, sway=-26, sleeve=-52)
AIR_DASH = pose(hip=(-4, 50), lean=58, head=14, front=(2, 24, -48), back=(-27, 31, -72), fore=(17, 2), rear=(-16, 2),
                hair=-72, curl=-4, flare=3, sway=-26, sleeve=-60)
BACK_DASH = pose(hip=(2, 47), lean=-16, head=10, front=(22, 15, 12), back=(10, 9, -12), fore=(15, -6), rear=(11, 7), hair=34,
                 curl=14, flare=3, sway=22, sleeve=40)
HURT_HIGH = pose(hip=(2, 41), lean=-26, head=-28, front=(13, 0, 6), back=(-6, 0, -10), fore=(13, 2), rear=(4, 13), hair=32,
                 sway=14, sleeve=30, eye='hurt', mouth='open')
HURT_LOW = pose(hip=(-5, 37), lean=40, head=26, front=(7, 0, 0), back=(-9, 0, -14), fore=(5, 15), rear=(9, 13), hair=-18,
                sway=-18, sleeve=-16, eye='hurt', mouth='open')
HURT_SIT = pose(CROUCH, hip=(-4, 24), lean=-4, head=-20, fore=(13, 4), rear=(-4, 14), hair=22, eye='hurt', mouth='open')
THROWN = pose(hip=(0, 40), lean=-14, head=-14, front=(15, 12, 10), back=(8, 4, -8), fore=(15, -8), rear=(13, -2), hair=28,
              curl=12, flare=3, sleeve=30, eye='hurt', mouth='open')
LYING = pose(hip=(0, 8), rot=-90, lean=0, head=-4, front=(7, 7, 10), back=(-3, 1, 0), fore=(-11, 12), rear=(-11, -6), hair=-30,
             sleeve=-50, eye='closed', flare=-1)


def spin(base, angles):
    return {i: pose(base, rot=a) for i, a in enumerate(angles)}


def step(phase, lean=3.0, reach=11.0, lift=6.0, back=False):
    """One walking pose; phase 0..1 runs through a full stride."""
    from math import cos, pi, sin
    a, b = phase * 2 * pi, phase * 2 * pi + pi
    foot = lambda t: (reach * cos(t), max(0.0, lift * (-sin(t) if not back else sin(t))),
                      -14 * max(0.0, -cos(t)) + 6 * max(0.0, cos(t)))
    bob = abs(sin(a)) * 1.6
    base = WALK if not back else GUARD_LEAN
    swing = cos(a)
    return pose(base, lean=lean, hip=(0, 41.2 + bob), front=foot(a), back=foot(b),
                fore=(9.5 - 2 * swing, 6 + swing) if not back else base['fore'],
                rear=(-7 + 7 * swing, 16.5) if not back else base['rear'],
                hair=(-16 if not back else 10) + 5 * sin(a), sway=(-8 if not back else 8) + 5 * cos(a), curl=6 * cos(a))


def around(count, **kind):
    return {i: step(i / count, **kind) for i in range(count)}


GROUPS = {
    'stand': (6, {0: STAND, 3: STAND_IN}, True),
    'sit': (9, {0: pose(STAND, hip=(0, 37), lean=5), 2: pose(CROUCH, hip=(-1, 27)), 4: CROUCH, 5: pose(CROUCH, hip=(-1, 28)),
                8: pose(STAND, hip=(0, 40), lean=2)}, False),
    'walkFront': (9, around(9), False),
    'walkBack': (9, around(9, lean=-6, reach=-9.0, lift=5.0, back=True), False),
    'jump': (11, {0: pose(STAND, hip=(0, 36), lean=8), 1: SQUAT, 2: SQUAT, 3: RISE, 4: blend(RISE, APEX, .6), 5: APEX,
                  6: pose(APEX, hip=(0, 56)), 7: blend(APEX, FALL, .4), 8: blend(APEX, FALL, .8), 9: FALL, 10: FALL_B}, False),
    'jumpFront': (11, {0: pose(SQUAT, hip=(0, 28), lean=22, fore=(10, 12), hair=-20, sleeve=-10),
                       1: pose(SQUAT, hip=(0, 33), lean=18), 2: pose(SQUAT, hip=(1, 36), lean=22),
                       3: pose(RISE, lean=16, hair=-10), **{4 + i: pose(TUCK, rot=a) for i, a in enumerate((34, 110, 185, 260, 320))},
                       9: pose(APEX, lean=12), 10: blend(APEX, FALL, .7)}, False),
    'jumpBack': (1, {0: pose(TUCK, lean=8, rot=-10)}, False),
    'dashFront': (9, {0: pose(STAND, hip=(2, 37), lean=22, hair=10, sleeve=14), 1: blend(STAND, DASH, .6), 2: blend(STAND, DASH, .8),
                      3: DASH, 4: DASH, 5: pose(DASH, hip=(-4, 35), hair=-68, curl=4, sleeve=-60, sway=-20),
                      6: pose(DASH, lean=20, head=4, front=(15, 0, 14), back=(-13, 0, -20), hip=(-2, 34), hair=12, sleeve=14, fore=(12, 8)),
                      7: pose(STAND, hip=(-1, 36), lean=-4, front=(14, 0, 14), back=(-9, 0, -12), hair=18, sleeve=24, sway=14),
                      8: pose(STAND, hip=(0, 41), hair=6)}, False),
    'dashFrontAir': (3, {0: TUCK, 1: blend(TUCK, AIR_DASH, .5), 2: blend(AIR_DASH, FALL, .6)}, False),
    'dashAirLoop': (2, {0: AIR_DASH, 1: pose(AIR_DASH, hip=(-4, 51), hair=-78, curl=6, sleeve=-68, sway=-20)}, False),
    'dashBack': (8, {0: pose(SQUAT, hip=(2, 34), lean=8), 2: pose(BACK_DASH, hip=(2, 40), front=(14, 0, 0), back=(4, 0, -20)),
                     3: blend(BACK_DASH, pose(BACK_DASH, hip=(2, 43)), .5), 4: BACK_DASH, 5: pose(BACK_DASH, hip=(2, 48), hair=40, sleeve=48),
                     6: pose(SQUAT, hip=(-3, 29), lean=20, front=(13, 0, 6), back=(-8, 0, -16), hair=-20, fore=(12, 10)),
                     7: pose(SQUAT, hip=(-1, 36), lean=10, front=(10, 0, 0), hair=-8)}, False),
    'dashBackAir': (9, {0: pose(TUCK, lean=6, rot=-8), 2: blend(TUCK, BACK_DASH, .6), 3: BACK_DASH,
                        4: pose(BACK_DASH, hip=(2, 48), hair=42, sleeve=50, curl=4), 5: blend(BACK_DASH, TUCK, .5), 6: pose(TUCK, lean=8),
                        8: blend(APEX, FALL, .6)}, False),
    'hitUpper': (3, {0: blend(STAND, HURT_HIGH, .45), 1: blend(STAND, HURT_HIGH, .8), 2: HURT_HIGH}, False),
    'hitUnder': (3, {0: blend(STAND, HURT_LOW, .5), 1: blend(STAND, HURT_LOW, .8), 2: HURT_LOW}, False),
    'hitSit': (3, {0: blend(CROUCH, HURT_SIT, .5), 1: blend(CROUCH, HURT_SIT, .8), 2: HURT_SIT}, False),
    'hitSpin': (7, {0: HURT_HIGH, 2: pose(HURT_LOW, lean=20), 4: pose(HURT_HIGH, lean=-10, head=20), 6: pose(HURT_LOW, lean=28)}, False),
    'hitAir': (7, {**spin(THROWN, (-22, -52, -84, -116, -142)), 5: pose(THROWN, rot=-158, hair=-60), 6: pose(THROWN, rot=-164, hair=-72, sleeve=10)}, False),
    'down': (8, {0: pose(THROWN, hip=(0, 24), rot=-152, hair=-20), 1: pose(THROWN, hip=(0, 18), rot=-128, lean=-4),
                 2: pose(LYING, hip=(0, 17), rot=-104, front=(10, 16, 20), back=(2, 10, 0)), 3: pose(LYING, hip=(0, 20), rot=-96, front=(12, 14, 20)),
                 4: pose(LYING, hip=(0, 14), rot=-92), 5: pose(LYING, hip=(0, 10), rot=-90), 7: LYING}, False),
    'standUp': (8, {0: pose(LYING, hip=(-2, 11), rot=-66, front=(4, 20, 0), back=(-4, 12, 0), lean=14, eye='open'),
                    1: pose(CROUCH, hip=(-4, 14), lean=-22, front=(14, 0, 8), back=(4, 0, 0), rear=(-12, 14), hair=8),
                    2: pose(CROUCH, hip=(-4, 18), lean=8, front=(12, 0, 0), back=(-6, 0, -40)), 3: CROUCH, 4: CROUCH,
                    7: pose(SQUAT, hip=(0, 35))}, False),
    'crash': (3, {0: pose(HURT_LOW, lean=18, head=18, hip=(-2, 38), eye='closed'), 1: pose(HURT_LOW, lean=8, head=-8, hip=(-3, 39), eye='closed', hair=14),
                  2: pose(HURT_LOW, lean=22, head=24, hip=(1, 38), eye='closed', hair=-20)}, False),
    # Both sleeves raised like a screen.
    'guardUpper': (3, {0: GUARD_LEAN, 1: pose(GUARD_LEAN, hip=(-3, 39), lean=-13), 2: pose(GUARD_LEAN, hip=(-5, 38), lean=-17, head=12,
                   fore=(11, -6), rear=(8, 1), eye='closed')}, False),
    'guardUnder': (3, {0: pose(CROUCH, lean=-4, hip=(-5, 23), fore=(12, -3), rear=(8, 4), head=10, eye='closed'),
                       2: pose(CROUCH, lean=6, fore=(12, 3), rear=(6, 8))}, False),
    'guardAir': (3, {0: pose(APEX, lean=0, fore=(12, 0), rear=(7, 5)), 2: pose(APEX, lean=-12, fore=(11, -6), rear=(8, 1), head=10, eye='closed')}, False),
    'guardBUpper': (3, {0: pose(GUARD_LEAN, lean=-4), 2: pose(GUARD_LEAN, hip=(-5, 37), lean=-24, head=0, fore=(12, -2), rear=(4, 8), eye='hurt')}, False),
    'guardBUnder': (3, {0: pose(CROUCH, lean=4, fore=(12, 3)), 2: pose(CROUCH, lean=-12, hip=(-5, 24), fore=(13, 1), rear=(2, 12), eye='hurt')}, False),
    'invin': (1, {0: STAND}, False),
}

# --- Her own actions -------------------------------------------------------
READY = pose(STAND, hip=(-2, 40), lean=-9, fore=(-9, 2), rear=(8, 7), front=(8, 0, 0), back=(-9, 0, -10), rod=(-150, 26), hair=6)
LUNGE = pose(hip=(7, 35), lean=20, head=2, front=(24, 0, 0), back=(-19, 0, -22), fore=(22, -1), rear=(-15, 6), rod=(2, 30),
             hair=-34, sway=-14, flare=3, sleeve=-26)
OVER = pose(STAND, hip=(-2, 43), lean=-14, head=-4, fore=(-2, -21), rear=(-6, -19), rod=(-118, 30), rear_rod=(-130, 24), hair=12,
            front=(6, 3, -8), back=(-8, 0, -12), sleeve=10)
CAST = pose(hip=(3, 39), lean=10, front=(14, 0, 0), back=(-11, 0, -18), fore=(22, -5), rear=(-12, 8), hair=-22, sleeve=-20, sway=-8, flare=1)
DRAW = pose(STAND, hip=(-2, 40), lean=-10, fore=(-11, 6), rear=(10, 4), hair=8, sleeve=16, head=4)
AIR_DRAW = pose(APEX, lean=-10, fore=(-10, 5), rear=(11, 2))
AIR_CAST = pose(APEX, lean=16, fore=(22, 1), rear=(-14, 2), hair=-36)
SEAL = pose(STAND, hip=(0, 41), lean=-2, fore=(12, -4), rear=(13.5, 0), head=6, eye='closed', hair=-4)
RAISE = pose(STAND, hip=(0, 43), lean=-6, head=-12, fore=(9, -21), rear=(-9, -20), front=(8, 0, 0), back=(-7, 0, -6), hair=8, flare=3,
             sleeve=6, mouth='open')


def swing(count, keys, loop=False):
    return count, keys, loop


GROUPS.update({
    # 300: a quick jab of one rod.
    'jab': swing(7, {0: pose(READY, hip=(0, 41), rod=(-60, 24), fore=(2, 4)), 1: pose(READY, lean=-4, rod=(-20, 24), fore=(4, 1)),
                     2: pose(CAST, hip=(2, 40), fore=(22, -3), rod=(-2, 25), arc=(44, -28, 2, 13)),
                     3: pose(CAST, hip=(2, 40), fore=(21, -2), rod=(4, 25)), 4: pose(CAST, hip=(1, 40), lean=5, fore=(16, 3), rod=(-14, 24)),
                     6: pose(STAND, rod=(-40, 22))}),
    # 320: the other hand follows, upwards.
    'jab2': swing(7, {0: pose(CAST, hip=(3, 39), lean=14, rear=(-4, 16), rear_rod=(80, 24), fore=(6, 8)), 1: pose(CAST, hip=(4, 39), rear=(8, 14), rear_rod=(40, 24), fore=(0, 10)),
                      2: pose(CAST, hip=(5, 39), lean=4, rear=(23, -4), rear_rod=(-22, 25), fore=(-8, 12), arc=(45, 58, -26, 14)),
                      3: pose(CAST, hip=(5, 39), lean=2, rear=(20, -10), rear_rod=(-38, 25), fore=(-9, 12)), 6: pose(STAND, rear_rod=(-60, 20), rear=(4, 8))}),
    # 301, 321: a step and a full-length thrust.
    'thrust': swing(9, {0: READY, 2: pose(READY, hip=(-4, 38), lean=-14, rod=(-172, 28)), 3: pose(LUNGE, hip=(3, 37), fore=(8, 2), rod=(0, 30)),
                        4: LUNGE, 5: pose(LUNGE, fore=(21, 1), rod=(5, 30), hair=-20), 7: pose(READY, lean=4, hip=(2, 38), front=(16, 0, 0), fore=(10, 8), rod=(-30, 26)),
                        8: pose(STAND, rod=(-50, 20))}),
    # 302: both rods brought down from overhead.
    'smash': swing(11, {0: pose(READY, fore=(2, -12), rod=(-100, 28)), 2: OVER, 4: pose(OVER, hip=(-3, 44), lean=-18, rod=(-140, 30), rear_rod=(-150, 24)),
                        5: pose(LUNGE, lean=10, fore=(18, -14), rear=(14, -14), rod=(-46, 31), rear_rod=(-60, 26), arc=(52, -128, -46, 15)),
                        6: pose(LUNGE, hip=(8, 32), lean=34, fore=(20, 9), rear=(17, 8), rod=(34, 31), rear_rod=(24, 27), arc=(53, -66, 34, 21)),
                        7: pose(LUNGE, hip=(8, 32), lean=36, fore=(18, 12), rear=(15, 11), rod=(40, 30), rear_rod=(30, 26)),
                        10: pose(STAND, hip=(1, 39), lean=8, rod=(20, 22), fore=(8, 12))}),
    # 303: a sweep along the floor.
    'sweep': swing(9, {0: pose(CROUCH, fore=(-8, 10), rod=(140, 26)), 2: pose(CROUCH, hip=(-3, 23), lean=4, fore=(-9, 12), rod=(155, 28), rear=(9, 8)),
                       3: pose(CROUCH, lean=26, fore=(12, 15), rod=(28, 29), front=(13, 0, 0), arc=(47, 92, 30, 13)),
                       4: pose(CROUCH, hip=(3, 22), lean=30, fore=(21, 8), rod=(13, 31), front=(15, 0, 0), back=(-15, 0, -40), rear=(-12, 8), hair=-30, arc=(54, 74, 13, 15)),
                       5: pose(CROUCH, hip=(3, 22), lean=28, fore=(20, 9), rod=(10, 31), front=(15, 0, 0), back=(-15, 0, -40), rear=(-12, 8)), 8: pose(CROUCH, rod=(-20, 20))}),
    # 304: a leap with a rising stroke.
    'rise': swing(10, {0: pose(SQUAT, fore=(-6, 15), rod=(120, 27)), 2: pose(SQUAT, hip=(2, 27), lean=30, fore=(4, 17), rod=(80, 29), front=(13, 0, 0)),
                       3: pose(LUNGE, hip=(6, 42), lean=12, fore=(22, 4), rod=(10, 31), front=(14, 4, 0), arc=(53, 80, 10, 16)),
                       4: pose(RISE, lean=-8, hip=(4, 58), fore=(15, -17), rod=(-58, 32), rear=(-10, 12), arc=(54, 24, -58, 22)),
                       5: pose(RISE, lean=-12, hip=(4, 60), fore=(6, -22), rod=(-88, 32), arc=(54, -30, -84, 12)), 7: APEX, 9: FALL}),
    # 305: a low run-through.
    'slide': swing(8, {0: pose(DASH, fore=(-10, 4), rod=(170, 24)), 2: pose(DASH, hip=(-2, 30), fore=(4, 8), rod=(6, 30)),
                       3: pose(LUNGE, hip=(4, 27), lean=38, head=8, fore=(21, 7), rod=(0, 33), rear=(18, 10), rear_rod=(8, 26), front=(26, 0, 4), back=(-25, 0, -34), hair=-58, sleeve=-50),
                       5: pose(LUNGE, hip=(4, 28), lean=34, fore=(20, 7), rod=(3, 32), hair=-40), 7: pose(STAND, hip=(0, 38), lean=6, rod=(-20, 20))}),
    # 306: a wheel of the rod in the air.
    'wheel': swing(8, {0: pose(APEX, fore=(-6, -14), rod=(-130, 26)), 1: pose(APEX, lean=8, fore=(12, -16), rod=(-50, 28), arc=(46, -140, -50, 13)),
                       2: pose(APEX, lean=20, fore=(20, 4), rod=(20, 29), arc=(50, -70, 22, 17)), 3: pose(APEX, lean=24, fore=(14, 15), rod=(60, 28), arc=(50, -10, 62, 14)),
                       4: pose(APEX, lean=18, fore=(8, 16), rod=(90, 26)), 7: FALL}),
    # 307: a thrust in the air.
    'lance': swing(8, {0: pose(AIR_DRAW, rod=(176, 28)), 2: pose(AIR_DRAW, lean=-16, rod=(-178, 30)), 3: pose(AIR_DASH, lean=40, hip=(0, 52), fore=(23, -6), rod=(-3, 34), rear=(-16, 4)),
                       4: pose(AIR_DASH, lean=42, hip=(0, 52), fore=(22, -5), rod=(0, 34), rear=(-16, 2), hair=-80), 7: FALL}),
    # 308: both rods straight down.
    'pierce': swing(8, {0: pose(TUCK, lean=6, fore=(8, -18), rear=(2, -18), rod=(-80, 26), rear_rod=(-95, 24)), 2: pose(TUCK, lean=-4, fore=(8, -19), rear=(1, -19), rod=(-96, 28), rear_rod=(-106, 26)),
                        3: pose(TUCK, lean=34, fore=(9, 19), rear=(5, 20), rod=(76, 32), rear_rod=(88, 30), front=(2, 30, -40), back=(-12, 26, -60), hair=-70),
                        4: pose(TUCK, lean=34, fore=(9, 19), rear=(5, 20), rod=(78, 33), rear_rod=(90, 31), front=(2, 30, -40), back=(-12, 26, -60), hair=-80), 7: FALL}),
    # 309: a stroke overhead in the air.
    'crown': swing(8, {0: pose(APEX, lean=14, fore=(12, 15), rod=(70, 26)), 2: pose(APEX, lean=18, fore=(14, 14), rod=(80, 28)),
                       3: pose(RISE, lean=2, fore=(15, -16), rod=(-50, 31), arc=(53, 40, -50, 18)), 4: pose(RISE, lean=-12, fore=(-4, -22), rod=(-108, 31), arc=(53, -20, -106, 20)),
                       5: pose(RISE, lean=-14, fore=(-8, -20), rod=(-125, 30)), 7: blend(APEX, FALL, .6)}),
    # 322: the whole body behind a kick, with both sleeves open.
    'finish': swing(11, {0: pose(READY, lean=-6), 2: pose(STAND, hip=(-2, 42), lean=-4, front=(6, 14, -10), fore=(-10, 4), rear=(-13, 4)),
                         3: pose(STAND, hip=(3, 42), lean=-24, head=4, front=(38, 38, -8), back=(0, 0, -6), fore=(-12, 2), rear=(-15, 3), hair=-30, flare=4, sleeve=-30, sway=-16, arc=(42, 50, -4, 14, 0, 14)),
                         4: pose(STAND, hip=(3, 42), lean=-24, head=4, front=(37, 37, -8), back=(0, 0, -6), fore=(-12, 3), rear=(-15, 4), hair=-20, flare=4, sleeve=-20),
                         7: pose(STAND, hip=(1, 40), lean=-6, front=(14, 8, 0)), 10: STAND}),
    # Shots and skills.
    'cast': swing(10, {0: DRAW, 2: pose(DRAW, lean=-14, fore=(-13, 2)), 3: CAST, 4: pose(CAST, fore=(23, -4)), 6: pose(CAST, hip=(3, 40), fore=(22, -3), hair=-12), 9: STAND}),
    'castUp': swing(10, {0: pose(DRAW, fore=(-4, 15)), 2: pose(DRAW, lean=6, hip=(-1, 36), fore=(2, 18)), 3: pose(CAST, lean=-4, hip=(1, 42), fore=(15, -18)),
                         6: pose(CAST, lean=-5, hip=(1, 42), fore=(14, -19), hair=-8), 9: STAND}),
    'castLow': swing(10, {0: pose(DRAW, fore=(-4, -12)), 2: pose(DRAW, hip=(-1, 36), fore=(-2, -18)), 3: pose(CAST, lean=24, hip=(3, 33), fore=(18, 13)),
                          6: pose(CAST, lean=22, hip=(3, 33), fore=(18, 14), hair=-12), 9: STAND}),
    'castAir': swing(8, {0: AIR_DRAW, 2: pose(AIR_DRAW, lean=-14, fore=(-13, 2)), 3: AIR_CAST, 5: pose(AIR_CAST, hair=-46, sleeve=-40), 7: blend(APEX, FALL, .6)}),
    'castAirLow': swing(8, {0: pose(AIR_DRAW, fore=(-4, -12)), 2: pose(AIR_DRAW, fore=(-2, -18)), 3: pose(AIR_CAST, lean=26, fore=(15, 16)),
                            5: pose(AIR_CAST, lean=26, fore=(15, 17), hair=-46), 7: blend(APEX, FALL, .6)}),
    # The lantern: knelt down with, lifted, thrown.
    'setLamp': swing(8, {0: pose(STAND, fore=(14, 2), lamp=True), 2: pose(CROUCH, fore=(17, 2), hip=(-1, 30), lamp=True), 4: pose(CROUCH, fore=(18, 6), lean=22, lamp=True),
                         5: pose(CROUCH, fore=(18, 8), lean=22), 7: pose(STAND, hip=(0, 38), lean=4)}),
    'tossLamp': swing(8, {0: pose(DRAW, lamp=True), 2: pose(DRAW, lean=-16, fore=(-14, -2), lamp=True), 3: pose(CAST, fore=(20, -12)), 5: CAST, 7: STAND}),
    # Hand shadows: the fox with both hands in front, the bird above the head.
    'fox': swing(9, {0: pose(SEAL, fore=(8, 6), rear=(9, 8)), 2: SEAL, 3: pose(CAST, hip=(3, 36), lean=18, fore=(21, 4), rear=(20, 9)), 6: pose(CAST, hip=(3, 36), lean=16, fore=(21, 5), rear=(20, 10), hair=-10), 8: STAND}),
    'bird': swing(9, {0: pose(SQUAT, fore=(8, 8), rear=(7, 9)), 2: pose(SQUAT, hip=(0, 29), fore=(10, 8), rear=(9, 10)), 3: RAISE, 6: pose(RAISE, fore=(13, -18), rear=(-13, -17), hair=-8), 8: STAND}),
    'seal': swing(4, {0: pose(SEAL, fore=(9, 4), rear=(9, 7)), 1: SEAL, 3: pose(SEAL, hip=(0, 40.4), hair=-12, sway=5)}),
    'blow': swing(9, {0: pose(STAND, fore=(12, 2), lamp=True), 2: pose(STAND, lean=-12, head=-8, fore=(14, -2), lamp=True),
                      3: pose(STAND, hip=(2, 40), lean=14, head=8, fore=(17, -2), lamp=True, mouth='open', hair=-18), 6: pose(STAND, hip=(2, 40), lean=14, head=10, fore=(17, 0), lamp=True, mouth='open', hair=-10), 8: STAND}),
    'needle': swing(9, {0: pose(READY, rod=(-120, 18)), 2: pose(READY, lean=-16, fore=(-12, -6), rod=(-175, 20)), 3: pose(LUNGE, fore=(21, 4)), 6: pose(LUNGE, fore=(21, 5), hair=-20), 8: STAND}),
    'needleAir': swing(7, {0: pose(AIR_DRAW, rod=(-120, 18)), 2: pose(AIR_DRAW, fore=(-10, -12), rod=(-150, 20)), 3: pose(AIR_CAST, lean=24, fore=(17, 12)), 6: blend(APEX, FALL, .6)}),
    'raise': swing(8, {0: pose(SQUAT, hip=(0, 34)), 2: RAISE, 4: pose(RAISE, hair=-10, flare=5, sleeve=-10, hip=(0, 42)), 5: pose(RAISE, hair=14, flare=3), 7: STAND}),
    'bow': swing(8, {0: STAND, 2: pose(STAND, lean=26, head=24, fore=(5, 17), rear=(-10, 12), eye='closed', hip=(-3, 41)),
                     5: pose(STAND, lean=30, head=28, fore=(3, 17), rear=(-12, 9), eye='closed', hip=(-4, 41)), 7: STAND}),
    'win': swing(6, {0: pose(STAND, fore=(12, -2), lamp=True, eye='smile'), 3: pose(STAND_IN, fore=(12, -1), lamp=True, eye='smile', head=6)}),
})


def sprite_pose(name, index):
    count, keys, loop = GROUPS[name]
    order = sorted(keys)
    before = max(k for k in order if k <= index)
    later = [k for k in order if k > index]
    if before == index or not later and not loop:
        return keys[before]
    after = later[0] if later else count
    target = keys[later[0]] if later else keys[order[0]]
    t = (index - before) / (after - before)
    base = blend(keys[before], target, t)
    base['arc'] = None
    return base
