"""Props, shadows and paper cuts: everything drawn that is not her body.

EFFECTS: name -> (function returning a Canvas-drawn image, pivot in pixels).
"""
from math import cos, pi, radians, sin

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

from puppet import (BLACK, BLACK_LIGHT, GOLD, GOLD_DARK, GOLD_LIGHT, INK, RED, RED_DARK, RED_LIGHT, WHITE, Canvas,
                    draw_lantern, smooth, turn)

DARK, CUT, CUT_HOT = (24, 10, 30), (255, 158, 70), (255, 226, 150)


def canvas(w, h, scale=4):
    return Canvas((w, h), (w // 2, h // 2), scale)


def soft(c):
    return c.finish(hard=False)


def glow(size, color, power=2.0, strength=255):
    """A light for additive blending: the falloff is in the colour."""
    y, x = np.mgrid[:size, :size] - (size - 1) / 2
    level = np.clip(1 - np.hypot(x, y) / (size / 2), 0, 1) ** power
    out = np.zeros((size, size, 4), np.uint8)
    out[..., :3] = level[..., None] * np.array(color)
    out[..., 3] = (level * strength).astype(np.uint8)
    return Image.fromarray(out)


def lantern(lit, flicker=0.0):
    c = canvas(64, 96)
    c.part([(-13, 44), (13, 44), (9, 39), (-9, 39)], BLACK, curved=False)
    c.stroke([(0, 40), (0, -33)], INK, 3.4, False)
    c.stroke([(0, 40), (0, -33)], BLACK_LIGHT, 1.6, False)
    c.stroke([(0, -34), (9, -37), (15, -33), (15, -30)], INK, 3.0)
    c.stroke([(0, -34), (9, -37), (15, -33), (15, -30)], GOLD, 1.3)
    draw_lantern(c, (4 + flicker, -32), 1.35)
    image = soft(c)
    if not lit:
        pixels = np.asarray(image).astype(np.float32)
        grey = pixels[..., :3] @ [.3, .5, .2]
        pixels[..., :3] = grey[..., None] * np.array([.42, .38, .5])
        image = Image.fromarray(pixels.astype(np.uint8))
    return image


def butterfly(wing):
    """A red paper butterfly; wing 0..1 is how far it is open."""
    c = canvas(32, 32, 8)
    for side, tone in ((-1, RED_DARK), (1, RED)):
        y = lambda v: v * (0.35 + 0.65 * wing) * side
        c.part([(-1, 0), (3, y(5)), (11, y(11)), (12, y(6)), (6, y(1.5))], tone, [([(4, y(4)), (9, y(8)), (9, y(5.5))], CUT_HOT)], line=.7)
        c.part([(-1, 0), (-5, y(5)), (-11, y(9)), (-9, y(3))], tone, [([(-4, y(3)), (-8, y(6.5)), (-7, y(3.6))], CUT)], line=.7)
    c.part([(-7, -.9), (8, -1.1), (8, 1.1), (-7, .9)], INK, line=0)
    return soft(c)


def flower(angle):
    """A window flower: the round paper cut her heavy shots throw."""
    c = canvas(64, 64, 6)
    c.dot((0, 0), 23, RED, INK)
    for k in range(8):
        a = angle + k * 45
        petal = [turn(p, a) for p in ((0, -8), (5.5, -16), (0, -28.5), (-5.5, -16))]
        c.part(petal, RED_LIGHT if k % 2 else RED, [([turn(p, a) for p in ((0, -12), (2.3, -17), (0, -23), (-2.3, -17))], CUT_HOT)], line=.8)
        c.part([turn(p, a + 22.5) for p in ((-1.7, -11), (1.7, -11), (2.6, -17), (-2.6, -17))], GOLD_LIGHT, line=0, curved=False)
    c.dot((0, 0), 8.5, RED_DARK, INK)
    for k in range(4):
        c.part([turn(p, angle + k * 90) for p in ((0, -1.5), (3, -4), (0, -7.5), (-3, -4))], GOLD_LIGHT, line=0)
    return soft(c)


def scrap(kind):
    c = canvas(16, 16, 8)
    shape = ([(-5, -3), (4, -5), (6, 2), (-3, 5)], [(0, -6), (5, 3), (-5, 2)], [(-6, 0), (0, -2), (6, 0), (0, 2)])[kind % 3]
    c.part(shape, (RED, GOLD, DARK)[kind // 3 % 3], line=.5, curved=False)
    return soft(c)


def needle():
    c = canvas(128, 32)
    c.stroke([(-62, 7), (-44, -6), (-24, 5), (-8, 0)], RED_DARK, 1.6)
    c.stroke([(-62, 7), (-44, -6), (-24, 5), (-8, 0)], RED_LIGHT, .8)
    c.part([(-12, -2.2), (30, -1.5), (56, 0), (30, 1.5), (-12, 2.2)], GOLD_LIGHT, [([(-12, 0), (56, 0), (30, 3), (-12, 3)], GOLD_DARK)], curved=False, line=.8)
    c.dot((-8, 0), 1.0, INK)
    return soft(c)


def pinned(step):
    """The needle upright in a shadow, its threads drawn tight."""
    c = canvas(128, 64)
    for k, x in enumerate((-58, -36, -16, 18, 38, 57)):
        sag = (4 if step else 1) * (-1) ** k
        c.stroke([(x, 29), (x * .5, 12 + sag), (0, -6)], RED_DARK, 1.5)
        c.stroke([(x, 29), (x * .5, 12 + sag), (0, -6)], RED_LIGHT, .7)
        c.part([(x - 2.5, 28), (x, 31.5), (x + 2.5, 28), (x, 25)], GOLD, curved=False, line=.5)
    c.part([(-1.9, -28), (1.9, -28), (1.2, 8), (0, 29), (-1.2, 8)], GOLD_LIGHT, [([(0, -30), (3, -30), (3, 30), (0, 30)], GOLD_DARK, 1)], curved=False, line=.9)
    return soft(c)


def shade_part(c, points, cuts=(), fill=DARK, curved=True):
    c.part(points, fill, line=.9, ink=(70, 22, 52), curved=curved)
    for cut in cuts:
        c.stroke(cut, CUT, 1.5)


def fox_head(opening, fade=0.0):
    """The hand-shadow fox, jaws opening by that many degrees."""
    c = canvas(160, 128)
    hinge = (-18, 12)
    jaw = lambda *ps: [turn(p, opening * .55, hinge) for p in ps]
    top = lambda *ps: [turn(p, -opening * .45, hinge) for p in ps]
    shade_part(c, [(-76, 50), (-64, 18), (-40, -6), (-14, 2), (-8, 26), (-26, 44), (-44, 62)],
               [[(-60, 46), (-48, 22), (-32, 10)], [(-48, 52), (-38, 34), (-24, 26)]])
    shade_part(c, jaw((-26, 12), (10, 14), (48, 22), (56, 26), (46, 30), (6, 33), (-20, 32)), [jaw((-12, 25), (14, 26), (36, 27))])
    for x in (14, 25, 36, 46):
        c.part(jaw((x - 3, 17 + x * .09), (x, 8 + x * .09), (x + 3, 17.6 + x * .09)), WHITE, line=.5, curved=False)
    shade_part(c, top((-44, 8), (-52, -18), (-58, -58), (-58, -58), (-34, -34), (-26, -60), (-26, -60), (-8, -30), (14, -16), (46, -2), (66, 6), (70, 11), (60, 15), (20, 15), (-18, 18)),
               [top((-50, -42), (-44, -28), (-38, -24)), top((-24, -46), (-20, -34), (-14, -28)), top((6, -6), (28, 2), (48, 6)), top((-34, 4), (-22, -4), (-8, -2))])
    for x in (18, 30, 42, 54):
        c.part(top((x - 3, 13.4), (x, 22), (x + 3, 13.4)), WHITE, line=.5, curved=False)
    c.part(top((-16, -12), (-4, -15), (6, -8), (-6, -7)), CUT_HOT, [(top((-3, -16), (1, -16), (1, -6), (-3, -6)), RED, 1)], line=1.0)
    return soft(c)


def bird(flap):
    """The hand-shadow bird; flap -1..1 from wings down to up."""
    c = canvas(160, 128)
    for depth, lag in ((0.86, .25), (1.0, 0)):
        a = -flap * 52 + lag * 20
        wing = lambda *ps: [turn((x * depth, y * depth), a if x < 0 else a * .9, (-4, 0)) for x, y in ps]
        shade_part(c, wing((8, 2), (-4, -14), (-26, -34), (-58, -46), (-74, -42), (-62, -36), (-68, -28), (-54, -27), (-58, -18), (-44, -19), (-46, -9), (-32, -11), (-16, 5)),
                   [wing((-14, -12), (-34, -26), (-56, -36)), wing((-12, -5), (-28, -16), (-44, -23))], DARK if depth == 1 else (52, 20, 50))
    shade_part(c, [(-40, 10), (-56, 4), (-66, 10), (-54, 16), (-60, 26), (-42, 20), (-14, 16), (16, 8), (34, -6), (46, -12), (60, -9), (48, -3), (44, 6), (24, 18), (-6, 24), (-30, 20)],
               [[(-26, 14), (0, 15), (20, 8)]])
    c.dot((42, -5), 2.3, CUT_HOT, RED)
    return soft(c)


def horse(phase):
    """A paper rider for the revolving lantern."""
    c = canvas(128, 128)
    s = [18 * sin(phase * 2 * pi + k * pi / 2) for k in range(4)]
    for root, swing in zip(((-26, 14), (-20, 14), (20, 12), (26, 12)), s):
        knee = root[0] + swing * .5, root[1] + 16
        shade_part(c, [(root[0] - 4, root[1]), (knee[0] - 2.6, knee[1]), (knee[0] + swing * .5 - 3, knee[1] + 17), (knee[0] + swing * .5 + 4, knee[1] + 17), (knee[0] + 2.8, knee[1]), (root[0] + 5, root[1])])
    shade_part(c, [(-34, 2), (-50, 10), (-56, 26), (-44, 20), (-32, 16), (-10, 22), (18, 22), (32, 12), (40, -6), (50, -4), (58, -10), (52, -22), (42, -32), (38, -24), (24, -12), (8, -2), (-16, -3)],
               [[(-26, 8), (-14, 14), (4, 15)], [(28, 4), (36, -12), (44, -22)], [(-22, 2), (0, 5), (20, 2)]])
    shade_part(c, [(-8, 2), (-10, -18), (-14, -26), (-4, -34), (6, -32), (10, -18), (20, -14), (10, -8), (9, 3)], [[(-4, -26), (0, -14), (2, -2)]], (70, 20, 44))
    shade_part(c, [(-7, -34), (-8, -46), (0, -52), (8, -46), (7, -34)], [], DARK)
    shade_part(c, [(-16, -44), (0, -60), (16, -44), (0, -48)], [[(-8, -48), (0, -54), (8, -48)]], (90, 22, 44))
    c.stroke([(14, -50), (30, 26)], INK, 3.0, False)
    c.stroke([(14, -50), (30, 26)], CUT, 1.3, False)
    c.part([(30, 24), (36, 34), (32, 44), (26, 32)], CUT_HOT, line=.8)
    c.dot((49, -19), 1.8, CUT_HOT, RED)
    return soft(c)


def eye(c, x, y, r=3.2):
    c.dot((x, y), r, CUT_HOT, RED)
    c.dot((x + r * .2, y), r * .42, INK)


def umbrella():
    c = canvas(128, 128)
    c.stroke([(0, 20), (0, 56)], INK, 7)
    shade_part(c, [(-7, 54), (12, 54), (12, 60), (-7, 60)], curved=False)
    shade_part(c, [(-42, 24), (-30, -18), (0, -56), (0, -56), (30, -18), (42, 24), (42, 24), (28, 17), (14, 24), (0, 17), (-14, 24), (-28, 17)],
               [[(0, -50), (-14, 20)], [(0, -50), (14, 20)], [(-4, -42), (-28, 14)], [(4, -42), (28, 14)]])
    eye(c, 8, -14, 9)
    c.part([(2, 4), (22, 2), (28, 24), (21, 40), (15, 24)], RED, line=1)
    return soft(c)


def oni():
    c = canvas(128, 128)
    shade_part(c, [(-20, 20), (-26, 58), (-10, 58), (-4, 30), (8, 32), (14, 58), (30, 58), (22, 18)], [[(-14, 28), (-18, 50)], [(16, 28), (20, 50)]])
    shade_part(c, [(-26, -18), (-30, 22), (0, 30), (28, 22), (26, -16), (4, -26)], [[(-16, 0), (0, 6), (16, 0)], [(-18, 12), (0, 18), (18, 12)]], (70, 20, 44))
    shade_part(c, [(20, -14), (44, -22), (48, -14), (30, 0)])
    shade_part(c, [(36, -60), (52, -60), (52, -8), (40, -8)], [[(44, -52), (44, -16)]], curved=False)
    for y in (-52, -40, -28):
        c.dot((36, y), 2.2, CUT, INK); c.dot((53, y), 2.2, CUT, INK)
    shade_part(c, [(-16, -24), (-20, -42), (-14, -62), (-8, -48), (8, -48), (14, -62), (20, -42), (16, -24), (0, -18)])
    eye(c, -4, -36); eye(c, 10, -36)
    c.stroke([(-8, -25), (-4, -28), (0, -25), (4, -28), (8, -25), (12, -28)], CUT_HOT, 1.6, False)
    return soft(c)


def nekomata():
    c = canvas(128, 128)
    for tip in ((-52, -44), (-34, -52)):
        c.stroke([(-26, 34), (-48, 12), (-40, -18), tip], DARK, 7.5)
        c.dot(tip, 5, CUT_HOT, RED)
    shade_part(c, [(-34, 56), (-36, 26), (-16, 6), (10, 6), (26, 18), (34, 56), (22, 56), (14, 34), (-10, 36), (-20, 56)], [[(-22, 30), (-6, 20), (12, 20)]])
    shade_part(c, [(4, 10), (2, -14), (4, -34), (4, -34), (16, -22), (30, -22), (42, -36), (42, -36), (44, -12), (36, 6), (20, 12)], [[(10, 2), (22, 7), (34, 1)]])
    eye(c, 18, -9, 3.6); eye(c, 34, -9, 3.0)
    return soft(c)


def rokurokubi():
    c = canvas(128, 128)
    shade_part(c, [(-46, 58), (-36, 14), (-16, 4), (4, 16), (14, 58)], [[(-34, 50), (-26, 20)], [(-4, 50), (-10, 20)], [(-38, 38), (4, 38)]], (70, 20, 44))
    c.stroke([(-16, 10), (-24, -14), (4, -26), (-4, -48), (20, -44), (30, -36)], INK, 9)
    c.stroke([(-16, 10), (-24, -14), (4, -26), (-4, -48), (20, -44), (30, -36)], (118, 62, 78), 6)
    shade_part(c, [(18, -34), (16, -54), (34, -62), (50, -50), (50, -32), (38, -22), (26, -24)], [[(22, -42), (34, -54), (46, -46)]])
    shade_part(c, [(18, -46), (8, -30), (12, -10), (22, -26)])
    eye(c, 36, -40); eye(c, 46, -40, 2.4)
    c.stroke([(34, -29), (40, -27), (46, -30)], RED_LIGHT, 1.8)
    return soft(c)


def tengu():
    c = canvas(128, 128)
    shade_part(c, [(-4, -8), (-30, -44), (-60, -50), (-50, -34), (-58, -22), (-44, -16), (-48, 0), (-32, 2), (-30, 18), (-4, 14)],
               [[(-10, -8), (-32, -30), (-50, -42)], [(-10, 0), (-30, -14), (-44, -22)]])
    shade_part(c, [(-16, 56), (-14, -8), (4, -18), (22, -8), (26, 56), (12, 50), (4, 58), (-6, 50)], [[(-6, 42), (-4, 4)], [(16, 42), (14, 4)]], (70, 20, 44))
    shade_part(c, [(-8, -16), (-10, -36), (4, -46), (18, -38), (20, -30), (44, -30), (44, -24), (20, -22), (14, -14)], [[(-4, -26), (4, -22)]])
    shade_part(c, [(-2, -44), (4, -58), (12, -44)], curved=False)
    eye(c, 10, -32)
    return soft(c)


def skull():
    """The giant skeleton that ends the parade."""
    c = canvas(256, 256)
    shade_part(c, [(-96, 20), (-100, -40), (-64, -92), (0, -104), (62, -84), (88, -38), (80, 6), (92, 28), (66, 34), (52, 48), (-20, 52), (-48, 40)],
               [[(-80, -10), (-74, -48), (-40, -80)], [(-20, -92), (4, -70), (-4, -52), (14, -40)], [(-60, 24), (-40, 18), (-24, 26)]])
    for x, r in ((-8, 24), (56, 18)):
        c.dot((x, -14), r, (8, 2, 12), CUT)
        c.dot((x + 4, -12), r * .42, CUT_HOT, RED)
    c.part([(26, 8), (34, 26), (18, 26)], (8, 2, 12), line=1.4, ink=CUT, curved=False)
    shade_part(c, [(-44, 62), (52, 62), (62, 84), (40, 104), (-14, 104), (-40, 88)], [[(-24, 88), (10, 94), (44, 86)]])
    for k in range(7):
        x = -26 + k * 12
        for y, d in ((46, 1), (70, -1)):
            c.part([(x - 5, y - 2 * d), (x + 5, y - 2 * d), (x + 4, y + 12 * d), (x - 4, y + 12 * d)], (236, 214, 190), line=1, curved=False)
    for k in range(5):
        a = [(-118 + k * 7, 120 - k * 3), (-112 + k * 16, 76 - k * 4), (-92 + k * 20, 58)]
        c.stroke(a, INK, 9); c.stroke(a, (236, 214, 190), 5)
    return soft(c)


def curtain(side):
    """One half of the stage curtain, 256 x 512, gold fringe below."""
    w, h = 256, 512
    y, x = np.mgrid[:h, :w].astype(np.float32)
    u = x if side < 0 else w - 1 - x
    fold = np.sin(u / 11.0 + np.sin(y / 90) * .8) * .5 + .5
    fold = fold * .65 + .35 * (np.sin(u / 4.3 + 1.3 + y / 160) * .5 + .5)
    base = np.array([178, 24, 40], np.float32)
    out = np.zeros((h, w, 4), np.float32)
    shade = (.32 + .78 * fold ** 1.3) * (1 - .25 * y / h)
    out[..., :3] = base * shade[..., None] + np.array([70, 22, 10]) * (fold ** 8)[..., None]
    out[..., 3] = 255
    edge = h - 40 + 5 * np.sin(u / 11)
    gold = np.array([232, 168, 62], np.float32)
    band = (y > edge - 12) & (y < edge)
    out[band, :3] = (gold * (.6 + .5 * fold[..., None]))[band]
    fringe = y >= edge
    out[fringe, :3] = (gold * (.45 + .6 * (np.sin(u * 1.7) * .5 + .5))[..., None])[fringe]
    out[fringe & (y > edge + 28 + 6 * np.sin(u * 1.1)), 3] = 0
    image = Image.fromarray(out.clip(0, 255).astype(np.uint8))
    d = ImageDraw.Draw(image)
    for cy in (150, 300):  # crest of a lantern in gold
        cx = 170 if side < 0 else 86
        d.ellipse((cx - 34, cy - 34, cx + 34, cy + 34), outline=(226, 160, 60, 255), width=5)
        d.rounded_rectangle((cx - 15, cy - 20, cx + 15, cy + 18), 9, outline=(226, 160, 60, 255), width=4)
        for k in (-8, 0, 8):
            d.line((cx - 14, cy + k, cx + 14, cy + k), fill=(226, 160, 60, 255), width=2)
    return image


def ring(size, width, color):
    y, x = np.mgrid[:size, :size] - (size - 1) / 2
    r = np.hypot(x, y) / (size / 2)
    level = np.clip(1 - np.abs(r - .8) / width, 0, 1) ** 1.5
    out = np.zeros((size, size, 4), np.uint8)
    out[..., :3] = level[..., None] * np.array(color)
    out[..., 3] = (level * 255).astype(np.uint8)
    return Image.fromarray(out)


def ink_burst(step):
    """Shadow bursting into paper strips."""
    c = canvas(256, 256, 3)
    rng = np.random.default_rng(7)
    for k in range(26):
        a, r = k * 360 / 26 + rng.uniform(-6, 6), rng.uniform(.7, 1.15)
        inner, outer = 14 + step * 26, (50 + step * 36) * r
        w = (9 - step * 1.8) * rng.uniform(.6, 1.2)
        tone = (DARK, DARK, (88, 18, 46), RED)[k % 4]
        c.part([turn((inner, -w * .5), a), turn(((inner + outer) / 2, -w), a), turn((outer, 0), a), turn(((inner + outer) / 2, w), a), turn((inner, w * .5), a)], tone, line=.6)
    if step == 0:
        c.dot((0, 0), 26, CUT_HOT, RED)
    return soft(c)


def screen_disc():
    """Her guard: a round paper screen with a cut pattern."""
    c = canvas(128, 128, 4)
    c.dot((0, 0), 54, (255, 214, 150), RED_DARK)
    for r in (50, 34, 18):
        c.stroke([(r * cos(radians(a)), r * sin(radians(a))) for a in range(0, 361, 15)], RED, 2.2)
    for k in range(12):
        c.stroke([turn((18, 0), k * 30), turn((50, 0), k * 30)], RED, 1.5, False)
    image = soft(c)
    alpha = np.asarray(image).copy()
    alpha[..., 3] = (alpha[..., 3] * .62).astype(np.uint8)
    return Image.fromarray(alpha)


def flat(color, size=32, alpha=255):
    return Image.new('RGBA', (size, size), color + (alpha,))


def card(open_width):
    c = canvas(32, 32, 8)
    w = max(1.2, 7 * open_width)
    c.part([(-w, -10), (w, -10), (w, 10), (-w, 10)], RED_LIGHT, [([(-w * .7, -8), (w * .7, -8), (w * .7, 8), (-w * .7, 8)], GOLD_LIGHT, 1)], curved=False, line=1)
    return soft(c)


def effects():
    out = {'blank': (flat((0, 0, 0), 32, 0), (16, 16))}
    mid = lambda image: (image, (image.width / 2, image.height / 2))
    for k, d in enumerate((-.7, 0, .7)):
        out[f'lamp{k}'] = (lantern(True, d), (32, 93))
    out['lampOut'] = (lantern(False), (32, 93))
    out['glow'] = mid(glow(256, (255, 150, 60), 1.8))
    out['spark'] = mid(glow(32, (255, 210, 130), 1.4))
    for k, w in enumerate((1.0, .72, .3, .72)):
        out[f'fly{k}'] = mid(butterfly(w))
    for k in range(3):
        out[f'flower{k}'] = mid(flower(k * 15))
    for k in range(9):
        out[f'scrap{k}'] = mid(scrap(k))
    out['needle'] = mid(needle())
    out['pin0'], out['pin1'] = ((pinned(k), (64, 61)) for k in range(2))
    for k, a in enumerate((8, 34, 62, 0)):
        out[f'fox{k}'] = (fox_head(a), (66, 106))
    for k, f in enumerate((.9, .25, -.6, .15)):
        out[f'bird{k}'] = mid(bird(f))
    for k in range(4):
        out[f'horse{k}'] = mid(horse(k / 4))
    for k, f in enumerate((umbrella, oni, nekomata, rokurokubi, tengu)):
        out[f'youkai{k}'] = (f(), (64, 124))
    out['skull'] = (skull(), (128, 226))
    out['curtainL'], out['curtainR'] = (curtain(-1), (256, 500)), (curtain(1), (0, 500))
    out['ring'] = mid(ring(128, .18, (255, 170, 80)))
    for k in range(3):
        out[f'burst{k}'] = mid(ink_burst(k))
    out['screen'] = mid(screen_disc())
    out['black'] = mid(flat((8, 2, 12)))
    for k, w in enumerate((.2, .6, 1.0)):
        out[f'card{k}'] = mid(card(w))
    return out


if __name__ == '__main__':
    import sys
    sheet, x, y, h = Image.new('RGBA', (1600, 1500), (96, 110, 130, 255)), 0, 0, 0
    for name, (image, _) in effects().items():
        if name.startswith('curtain'):
            image = image.resize((128, 256))
        if x + image.width > 1600:
            x, y, h = 0, y + h, 0
        sheet.alpha_composite(image, (x, y))
        x, h = x + image.width, max(h, image.height)
    sheet.crop((0, 0, 1600, y + h)).save(sys.argv[1])
