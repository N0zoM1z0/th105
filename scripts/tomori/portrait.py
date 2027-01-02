"""Her larger pictures: bust, cut-in, cards, name tiles and spell backgrounds."""
from math import cos, pi, radians, sin

import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageFilter, ImageFont

import fx
from poses import sprite_pose
from puppet import (BLACK, BLACK_DARK, BLACK_LIGHT, EYE, EYE_LIGHT, GOLD, GOLD_DARK, GOLD_LIGHT, HAIR, HAIR_DARK, HAIR_LIGHT,
                    HAIR_SHINE, INK, RED, RED_DARK, RED_LIGHT, SKIN, SKIN_DARK, SKIN_DEEP, WHITE, WHITE_DARK, Canvas,
                    draw, draw_lantern, turn)

SKIN_SOFT, BLUSH = (250, 208, 186), (255, 158, 140)
NAME = 'tomori'
NUMBER = 22  # of the character in th123, whose own numbers end at 21


def eye(c, x, y, w, h, look, mirror, mood):
    """One large eye; mirror is the side its outer corner is on."""
    p = lambda a, b: (x + a * mirror * w, y + b * h)
    if mood in ('smile', 'closed'):
        bend = -.55 if mood == 'smile' else .5
        c.stroke([p(-1, .2), p(-.45, .2 + bend * .8), p(.3, .2 + bend), p(1.1, .1)], INK, 5)
        c.stroke([p(1.1, .1), p(1.35, -.12)], INK, 3)
        return
    low = .45 if mood == 'sly' else .0
    c.part([p(-1, .15), p(-.5, -.75 + low), p(.2, -.95 + low), p(.95, -.55 + low), p(1.02, .1), p(.7, .8), p(.05, 1.0), p(-.6, .8)], WHITE,
           [([p(-1.2, -1.2), p(1.3, -1.2), p(1.3, -.25 + low), p(-1.2, -.15 + low)], WHITE_DARK, 1)], line=0)
    ix = x + look * w
    iris = [(ix + w * .66 * cos(radians(a)), y + .06 * h + h * .92 * sin(radians(a))) for a in range(0, 360, 24)]
    c.part(iris, EYE, [([(ix - w, y + h * .15), (ix + w, y + h * .15), (ix + w, y + h * 1.2), (ix - w, y + h * 1.2)], (226, 78, 40), 1),
                       ([(ix - w * .5, y + h * .55), (ix, y + h * .4), (ix + w * .5, y + h * .55), (ix, y + h * 1.05)], EYE_LIGHT),
                       ([(ix - w, y - h), (ix + w, y - h), (ix + w, y - h * .42 + low * h), (ix - w, y - h * .42 + low * h)], (96, 10, 30), 1)], line=1.0)
    c.part([(ix + w * .25 * cos(radians(a)), y + .04 * h + h * .42 * sin(radians(a))) for a in range(0, 360, 30)], INK, line=0)
    c.dot((ix - w * .28, y - h * .36 + low * h * .8), w * .2, WHITE)
    c.dot((ix + w * .3, y + h * .46), w * .1, (255, 226, 190))
    c.stroke([p(-1.05, .2), p(-.75, -.45 + low), p(-.1, -.98 + low), p(.6, -.85 + low), p(1.08, -.2 + low * .6), p(1.2, .12)], INK, 5.5)
    c.stroke([p(.95, -.35 + low * .6), p(1.45, -.5 + low * .5)], INK, 3.2)
    c.stroke([p(.55, .88), p(.9, .5)], INK, 1.8)
    c.stroke([p(-.8, -.95 + low), p(.0, -1.38 + low), p(.85, -1.1 + low)], SKIN_DEEP, 1.5)


def bust(mood='calm', lamp=True, size=(512, 512), at=(0, 0)):
    """Three-quarter bust facing right. mood: calm, smile, sly, hurt, open."""
    c = Canvas(size, at, 3)
    hair = lambda pts, *shades, fill=HAIR: c.part(pts, fill, shades, line=2.6)
    # Hair down the back.
    hair([(168, 96), (120, 190), (98, 320), (84, 440), (70, 540), (200, 548), (330, 548), (392, 470), (388, 330), (372, 190), (340, 90)],
         ([(150, 220), (128, 340), (110, 460), (100, 550), (150, 550), (170, 400), (180, 260)], HAIR),
         ([(330, 250), (350, 360), (352, 480), (340, 550), (364, 550), (380, 420), (372, 280)], HAIR), fill=HAIR_DARK)
    for x, d in ((132, -30), (154, -26), (346, 10), (362, 16)):
        c.stroke([(x, 300), (x + d * .4, 400), (x + d, 520)], HAIR_LIGHT, 2.0)
    # Bow of the sash behind her.
    c.part([(126, 470), (60, 420), (34, 452), (44, 512), (120, 530)], BLACK, [([(40, 480), (120, 500), (120, 540), (40, 530)], BLACK_DARK)], line=2.6)
    # Kimono.
    c.part([(206, 318), (150, 342), (124, 400), (132, 470), (126, 560), (350, 560), (346, 470), (352, 396), (330, 344), (284, 318)], RED,
           [([(120, 330), (190, 350), (176, 450), (182, 560), (110, 560)], RED_DARK), ([(318, 350), (300, 430), (310, 560), (340, 560), (340, 420)], RED_LIGHT)], line=3)
    c.part([(246, 262), (222, 276), (222, 330), (252, 362), (284, 330), (286, 276)], SKIN, [([(220, 270), (292, 262), (290, 296), (254, 316), (226, 300)], SKIN_DARK)], line=2.4)
    for inner, outer, tone, shade in (((236, 318), (196, 326), BLACK, BLACK_LIGHT), ((282, 318), (318, 330), BLACK, BLACK_LIGHT)):
        tip = (252, 430) if inner[0] < 250 else (232, 424)
        c.part([inner, outer, (tip[0] + (-22 if inner[0] < 250 else 24), tip[1]), tip], tone, curved=False, line=2.4)
        c.stroke([(inner[0] * .55 + outer[0] * .45, inner[1] + 6), (tip[0] + (-9 if inner[0] < 250 else 12), tip[1] - 8)], GOLD, 2.6)
        c.part([inner, (inner[0] + (-14 if inner[0] < 250 else 14), inner[1] + 2), (tip[0], tip[1] - 30), (tip[0] + (4 if inner[0] < 250 else -4), tip[1] - 46)], WHITE, curved=False, line=1.6)
    # Sash.
    c.part([(134, 458), (342, 458), (348, 528), (128, 528)], BLACK, [([(300, 456), (350, 456), (350, 530), (306, 530)], BLACK_LIGHT)], curved=False, line=3)
    for k in range(6):
        x = 156 + k * 34
        c.part([(x - 9, 493), (x, 480), (x + 9, 493), (x, 506)], GOLD_LIGHT if k > 2 else GOLD, curved=False, line=1.2)
    c.stroke([(132, 468), (344, 468)], GOLD, 3); c.stroke([(130, 519), (346, 519)], GOLD, 3)
    # Left arm, lowered, hidden in the sleeve.
    c.part([(160, 340), (118, 366), (92, 430), (62, 520), (70, 560), (170, 560), (184, 470), (190, 380)], RED,
           [([(150, 350), (120, 420), (96, 560), (40, 560), (60, 440), (110, 350)], RED_LIGHT), ([(186, 380), (160, 450), (150, 560), (200, 560)], RED_DARK)], line=3)
    c.dot((164, 356), 8, GOLD, INK); c.dot((162, 353), 3, GOLD_LIGHT)
    # Face.
    head = (262, 178)
    c.part([(190, 130), (186, 190), (196, 232), (222, 266), (256, 290), (262, 291), (294, 270), (322, 230), (332, 186), (326, 130), (260, 84)], SKIN,
           [([(186, 120), (340, 120), (336, 160), (300, 150), (250, 158), (214, 166), (208, 230), (236, 280), (190, 260)], SKIN_SOFT),
            ([(184, 110), (340, 110), (336, 142), (270, 136), (212, 150), (200, 230), (184, 220)], SKIN_DARK)], line=2.6)
    brows = {'calm': (0, 0), 'smile': (-5, -2), 'sly': (4, 2), 'hurt': (-4, 9), 'open': (-4, 0)}[mood]
    state = {'smile': 'smile', 'hurt': 'hurt', 'sly': 'sly'}.get(mood, 'open')
    if state == 'hurt':
        eye(c, 234, 198, 22, 17, .0, -1, 'sly'); eye(c, 303, 196, 18, 17, -.05, 1, 'closed')
    else:
        eye(c, 234, 198, 23, 23, .12, -1, state); eye(c, 303, 196, 18, 22, .05, 1, state)
    c.stroke([(208, 163 + brows[0] + brows[1]), (232, 155 + brows[0]), (256, 160 + brows[0] - brows[1])], HAIR_DARK, 3.2)
    c.stroke([(286, 160 + brows[0] - brows[1]), (306, 153 + brows[0]), (322, 161 + brows[0] + brows[1])], HAIR_DARK, 3.2)
    for x in (212, 306):
        for k in range(3):
            c.stroke([(x + k * 7, 232), (x + k * 7 - 4, 240)], BLUSH, 2.2, False)
    c.stroke([(280, 222), (284, 230), (279, 232)], SKIN_DEEP, 1.8)
    if mood in ('smile', 'open'):
        c.part([(258, 250), (272, 253), (288, 248), (282, 262), (270, 267), (262, 261)], (150, 30, 44), [([(262, 260), (272, 257), (284, 260), (272, 272)], (244, 122, 110))], line=1.6)
    elif mood == 'hurt':
        c.stroke([(260, 257), (266, 252), (272, 257), (278, 252), (284, 257)], SKIN_DEEP, 2.6)
    elif mood == 'sly':
        c.stroke([(258, 250), (270, 256), (288, 246)], SKIN_DEEP, 2.8)
    else:
        c.stroke([(262, 253), (272, 256), (283, 252)], SKIN_DEEP, 2.6)
    # Fringe and crown.
    hair([(176, 196), (158, 160), (164, 92), (206, 44), (262, 30), (318, 46), (350, 96), (352, 156), (343, 206), (343, 206), (333, 168), (324, 146),
          (316, 178), (316, 178), (302, 150), (292, 142), (286, 180), (286, 180), (270, 150), (258, 142), (248, 184), (248, 184), (232, 152), (220, 146), (206, 190), (206, 190), (198, 168)],
         ([(170, 120), (190, 84), (262, 62), (330, 84), (346, 130), (324, 112), (262, 92), (204, 108), (176, 150)], HAIR_LIGHT),
         ([(216, 84), (264, 72), (314, 88), (326, 104), (264, 88), (212, 102)], HAIR_SHINE),
         ([(158, 100), (172, 80), (176, 150), (186, 200), (160, 180)], HAIR_DARK))
    for root, tip in (((236, 60), (226, 142)), ((262, 56), (264, 138)), ((292, 60), (300, 140)), ((206, 74), (196, 160)), ((324, 82), (332, 140))):
        c.stroke([root, ((root[0] + tip[0]) / 2 + (tip[0] - root[0]) * .3, (root[1] + tip[1]) / 2), tip], HAIR_DARK, 2.0)
    # Side locks with gold tubes.
    for pts, tube in ((((168, 130), (196, 150), (200, 240), (196, 330), (184, 392), (184, 392), (166, 330), (160, 240)), (180, 286, 19)),
                      (((340, 130), (352, 150), (356, 240), (350, 320), (340, 372), (340, 372), (332, 310), (334, 230)), (344, 280, 13))):
        hair(pts, ([(pts[0][0] - 8, 130), (pts[0][0] + 6, 150), (pts[0][0] + 6, 330), (pts[0][0] + 10, 400), (pts[0][0] - 12, 330)], HAIR_DARK),
             ([(pts[1][0] - 12, 170), (pts[1][0] - 5, 170), (pts[1][0] - 5, 262), (pts[1][0] - 11, 262)], HAIR_LIGHT))
        x, y, w = tube
        c.part([(x - w, y - 9), (x + w, y - 9), (x + w, y + 11), (x - w, y + 11)], GOLD, [([(x - w, y - 10), (x - w * .3, y - 10), (x - w * .3, y + 12), (x - w, y + 12)], GOLD_DARK, 1),
                                                                                         ([(x + w * .2, y - 6), (x + w * .6, y - 6), (x + w * .6, y + 8), (x + w * .2, y + 8)], GOLD_LIGHT, 1)], curved=False, line=2.2)
    # Fox mask on the side of her head.
    m = lambda x, y: turn((176 + x * 1.06, 84 + y * 1.06), -20, (176, 84))
    c.part([m(-46, -2), m(-52, -58), m(-52, -58), m(-28, -34), m(6, -36), m(28, -62), m(28, -62), m(30, -6), m(10, 30), m(-6, 42), m(-6, 42), m(-28, 26)], WHITE,
           [([m(-58, -66), m(-28, -34), m(-26, 30), m(-58, 20)], WHITE_DARK), ([m(8, -20), m(20, -20), m(16, 10), m(4, 24)], (255, 255, 250))], line=3)
    c.part([m(-45, -44), m(-34, -31), m(-41, -22)], RED, line=0); c.part([m(22, -48), m(23, -26), m(11, -34)], RED, line=0)
    c.stroke([m(-36, -4), m(-26, 2), m(-15, -2)], INK, 3.6); c.stroke([m(6, -4), m(15, -1), m(24, -9)], INK, 3.6)
    c.stroke([m(-6, -24), m(-6, -10)], RED, 5); c.stroke([m(-14, -22), m(-13, -14)], RED, 3); c.stroke([m(2, -23), m(1, -15)], RED, 3)
    c.stroke([m(-34, 10), m(-20, 12)], RED_LIGHT, 2.6); c.stroke([m(8, 12), m(20, 6)], RED_LIGHT, 2.6)
    c.dot(m(-6, 30), 3.6, INK)
    c.stroke([m(-38, 10), (140, 176), (152, 230), (138, 272)], RED, 5)
    c.dot((138, 276), 7, GOLD, INK)
    c.part([(132, 282), (145, 282), (152, 320), (126, 320)], RED, [([(138, 280), (152, 280), (154, 322), (142, 322)], RED_DARK, 1)], curved=False, line=2.2)
    # Right arm raised, with the lantern.
    if lamp:
        c.part([(322, 346), (372, 352), (420, 338), (444, 352), (452, 420), (446, 500), (404, 520), (372, 470), (336, 430)], RED,
               [([(330, 350), (420, 342), (440, 360), (380, 372), (330, 366)], RED_LIGHT), ([(452, 390), (420, 420), (390, 480), (400, 530), (460, 510)], RED_DARK)], line=3)
        c.part([(430, 352), (446, 346), (456, 420), (450, 500), (436, 506), (440, 420)], BLACK, [([(444, 350), (450, 350), (456, 500), (448, 500)], GOLD)], line=2.4)
        c.stroke([(446, 318), (446, 350)], GOLD_DARK, 4)
        draw_lantern(c, (446, 346), 4.9)
        c.part([(424, 330), (422, 308), (434, 292), (452, 288), (462, 296), (463, 318), (448, 334)], SKIN, [([(420, 318), (440, 322), (466, 312), (460, 340), (420, 340)], SKIN_DARK)], line=2.4)
        for k, (x, y) in enumerate(((430, 306), (440, 303), (450, 302), (459, 303))):
            c.part([(x - 5, y - 7), (x + 1, y - 10), (x + 6, y - 6), (x + 6, y + 9), (x + 1, y + 13), (x - 5, y + 9)], SKIN, [([(x - 6, y + 4), (x + 7, y + 4), (x + 7, y + 15), (x - 6, y + 15)], SKIN_DARK, 1)], line=1.6)
        c.dot((340, 372), 8, GOLD, INK); c.dot((338, 369), 3, GOLD_LIGHT)
    return c.finish(hard=False)


def lit(image, center, radius=300, strength=.42):
    """Warm light from the lantern over the picture."""
    pixels = np.asarray(image).astype(np.float32).copy()
    y, x = np.mgrid[:image.height, :image.width]
    near = np.clip(1 - np.hypot(x - center[0], y - center[1]) / radius, 0, 1)[..., None] ** 1.4
    pixels[..., :3] += near * strength * np.array([255, 150, 60]) * (.35 + pixels[..., :3] / 400)
    far = np.clip(np.hypot(x - center[0], y - center[1]) / 620, 0, 1)[..., None]
    pixels[..., :3] *= 1 - .2 * far * np.array([.8, 1.0, .7])
    return Image.fromarray(pixels.clip(0, 255).astype(np.uint8))


def over(base, image, at=(0, 0)):
    layer = Image.new('RGBA', base.size, (0, 0, 0, 0))
    layer.paste(image, at)
    return Image.alpha_composite(base, layer)


def tinted(image, color, alpha=1.0):
    mask = image.getchannel('A').point(lambda v: int(v * alpha))
    out = Image.new('RGBA', image.size, color + (0,))
    out.putalpha(mask)
    return out


def paper(w, h, seed, tone=(214, 128, 58)):
    """The lit screen of a shadow play."""
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[:h, :w]
    light = np.clip(1.1 - np.hypot((x - w / 2) / w, (y - h * .45) / h) * 1.35, .12, 1)
    noise = Image.fromarray((rng.random((h // 4, w // 4)) * 255).astype(np.uint8)).resize((w, h), Image.BICUBIC)
    grain = .92 + .16 * np.asarray(noise) / 255
    weave = 1 - .05 * ((x % 4 == 0) | (y % 4 == 0))
    return Image.fromarray(((light * grain * weave)[..., None] * np.array(tone)).clip(0, 255).astype(np.uint8)).convert('RGBA')


def silhouette(image, color=(26, 6, 20), alpha=.92):
    return tinted(image, color, alpha)


def backdrop(kind):
    """Spell background: paper screen with moving-looking silhouettes."""
    w, h = 800, 533
    base = paper(w, h, kind, [(190, 92, 40), (168, 62, 46), (92, 78, 150), (170, 26, 34)][kind])

    def put(image, scale, x, y, alpha=.8, plain=False):
        image = image.resize((int(image.width * scale), int(image.height * scale)), Image.LANCZOS)
        if not plain:  # keep the glowing cuts
            image.putalpha(image.getchannel('A').point(lambda v: int(v * alpha)))
        return over(base, silhouette(image, alpha=alpha) if plain else image, (int(x), int(y)))

    if kind == 0:
        for k in range(7):
            base = put(fx.horse(k / 4), 1.5, 20 + k * 112, 250 + 60 * cos(k * 1.1), .78)
        base = put(fx.lantern(True), 3.4, 292, 60, .5)
    elif kind == 1:
        for k, f in enumerate((fx.umbrella, fx.oni, fx.nekomata, fx.rokurokubi, fx.tengu)):
            base = put(f(), 1.55, 10 + k * 128, 300, .85)
        base = put(fx.skull(), 2.0, 300, 10, .42)
    elif kind == 2:
        for k, (n, i) in enumerate((('stand', 0), ('smash', 5), ('thrust', 4), ('wheel', 2), ('cast', 4))):
            figure, _ = draw(sprite_pose(n, i), scale=12, zoom=2)
            base = put(figure, .9, -130 + k * 150, 120, .25 + k * .15, True)
    else:
        left, right = fx.curtain(-1).resize((400, 620)), fx.curtain(1).resize((400, 620))
        base = over(over(base, left, (0, -30)), right, (400, -30))
    dark = np.asarray(base.convert('RGB')).astype(np.float32) * .82
    return Image.fromarray(dark.astype(np.uint8)).convert('RGBA')


def card(number):
    """Card pictures, 41 x 65; the frame is drawn by hand like the rest."""
    spell = number >= 200
    w, h = 41 * 4, 65 * 4
    base = paper(w, h, number, (226, 138, 62) if spell else (176, 170, 186))
    art = {100: (fx.fox_head(34), 1.15), 101: (fx.bird(.9), 1.1), 102: (fx.lantern(True), 2.2), 103: (draw(sprite_pose('stand', 0), scale=12, zoom=2)[0], .9),
           200: (fx.horse(.1), 1.35), 201: (fx.skull(), .8), 202: (draw(sprite_pose('thrust', 4), scale=12, zoom=2)[0], .8), 203: (None, 1)}[number]
    if art[0] is None:
        base = over(over(base, fx.curtain(-1).resize((82, 250))), fx.curtain(1).resize((82, 250)), (82, 0))
    else:
        image = art[0].crop(art[0].getbbox())
        ratio = min(140 / image.width, 190 / image.height)
        image = image.resize((int(image.width * ratio), int(image.height * ratio)), Image.LANCZOS)
        place = (w - image.width) // 2, (h - image.height) // 2 + 6
        if number == 103:
            base = over(base, silhouette(image, alpha=.55), (place[0] + 26, place[1]))
            base = over(base, image, (place[0] - 14, place[1]))
        elif number == 102:
            base = over(base, image, place)
        else:
            base = over(base, silhouette(image, (34, 6, 26), 1) if number == 202 else image, place)
    d = ImageDraw.Draw(base)
    edge = (150, 20, 34) if spell else (60, 56, 78)
    d.rectangle((0, 0, w - 1, h - 1), outline=edge, width=10)
    d.rectangle((9, 9, w - 10, h - 10), outline=(238, 190, 96) if spell else (196, 194, 210), width=3)
    return base.resize((41, 65), Image.LANCZOS)


def font(size):
    for path in ('/mnt/c/Windows/Fonts/NotoSerifJP-VF.ttf', '/usr/share/fonts/opentype/noto/NotoSerifCJK-Black.ttc',
                 '/mnt/c/Windows/Fonts/yumindb.ttf', '/mnt/c/Windows/Fonts/msmincho.ttc'):
        try:
            face = ImageFont.truetype(path, size)
            if 'VF' in path:
                face.set_variation_by_axes([900])
            return face
        except OSError:
            pass
    return None


def name_tile(w, h):
    """Her title above her name, in the grey and gold of the other names."""
    big = Image.new('RGBA', (w * 2, h * 2), (0, 0, 0, 0))
    d = ImageDraw.Draw(big)
    title, name = ('幕の向こうの演者', '影縫 灯') if font(20) else ('Behind the curtain', 'TOMORI')
    for text, size, base, fill, edge in ((title, 25, h * .5, (250, 222, 120), (84, 50, 12)),
                                         (name, 66, h * 1.55, (84, 80, 92), (255, 255, 255))):
        face = font(size) or ImageFont.load_default(size)
        d.text((w, base), text, font=face, anchor='ms', fill=fill + (255,), stroke_width=4, stroke_fill=edge + (255,))
    return big.resize((w, h), Image.LANCZOS)


MOODS = dict(calm='普決', smile='嬉', sly='余怒', hurt='負汗惑', open='驚')
PARTS = 7  # and one more for th123


def circle():
    """The ring that turns behind the standing figure of th123's select screen."""
    size, middle = 512, 256
    image = Image.new('RGB', (size, size))
    d = ImageDraw.Draw(image)

    def ring(radius, width, color):
        d.ellipse((middle - radius, middle - radius, middle + radius, middle + radius), outline=color, width=width)

    def at(radius, angle):
        return middle + radius * cos(radians(angle)), middle + radius * sin(radians(angle))

    for radius, width, color in ((246, 8, (255, 150, 50)), (226, 4, (190, 70, 30)), (150, 6, (255, 170, 70)), (58, 8, (255, 200, 110))):
        ring(radius, width, color)
    for k in range(16):  # the slats of a revolving lantern
        a = k * 22.5
        d.polygon([at(158, a - 7), at(218, a - 4), at(218, a + 4), at(158, a + 7)], outline=(230, 100, 40), width=4)
    for k in range(8):
        d.line([at(66, k * 45), at(146, k * 45 + 22.5), at(66, k * 45 + 45)], fill=(200, 80, 36), width=5)
    return Image.blend(image, image.filter(ImageFilter.GaussianBlur(7)), .35).resize((128, 128), Image.LANCZOS)


def pictures(part):
    """Part `part` of: served name -> (image, bits per pixel)."""
    out = {}
    if part == 0:
        calm = lit(bust('calm'), (446, 410))
        out[f'data/scene/select/character/cha_{NAME}.cv2'] = calm.crop((112, 0, 351, 512)).resize((224, 480), Image.LANCZOS), 32
        cell = over(paper(47 * 4, 95 * 4, 1, (226, 120, 60)), calm.crop((118, 20, 118 + 246, 20 + 492)).resize((188, 376), Image.LANCZOS), (0, 4)).resize((47, 95), Image.LANCZOS)
        ImageDraw.Draw(cell).rectangle((0, 0, 46, 94), outline=(40, 8, 20, 255))
        out['data/scene/select/character/chm_random.cv2'] = cell, 24
        out['data/scene/select/character/chr_name_rnd.cv2'] = name_tile(256, 64), 32
        fade = np.asarray(calm.crop((136, 142, 136 + 240, 142 + 96)).resize((160, 64), Image.LANCZOS)).copy()
        fade[..., 3] = (fade[..., 3] * np.clip((159 - np.arange(160)) / 24, 0, 1)).astype(np.uint8)
        out[f'data/character/{NAME}/face/face000.cv2'] = Image.fromarray(fade), 32
        stand = Image.new('RGBA', (640, 480), (0, 0, 0, 0))
        stand.paste(calm.resize((480, 480), Image.LANCZOS), (10, 0))
        out[f'data/stand/{NAME}.cv2'] = stand, 32
        for number in (100, 101, 102, 103, 200, 201, 202, 203):
            out[f'data/card/{NAME}/card{number}.cv2'] = card(number), 24
    elif part == PARTS:
        folder = 'data/scene/select/character/'
        calm = lit(bust('calm'), (446, 410))
        wide = calm.crop((-84, 36, 596, 291)).resize((512, 192), Image.LANCZOS)
        strip = over(paper(32 * 4, 128 * 4, 1, (226, 120, 60)), calm.crop((196, 0, 324, 512)).resize((128, 512), Image.LANCZOS)).resize((32, 128), Image.LANCZOS)
        out[f'{folder}09b_character/character_{NUMBER}.cv2'] = wide, 32
        out[f'{folder}05a_selcha/selcha_{NUMBER}.cv2'] = strip, 24
        out[f'{folder}01b_name/name_{NUMBER}.cv2'] = name_tile(256, 64), 32
        out[f'{folder}08b_circle/circle_{NUMBER}.cv2'] = circle().convert('RGBA'), 24
    elif part == 1:
        out[f'data/stand/cutin/{NAME}.cv2'] = lit(bust('sly'), (446, 410)), 32
        for kind in range(4):
            out[f'data/character/{NAME}/back/spell{kind:03}.cv2'] = backdrop(kind), 24
    else:
        mood, letters = list(MOODS.items())[part - 2]
        image = lit(bust(mood), (446, 410))
        for letter in letters:
            out[f'data/character/{NAME}/stand/{letter}.cv2'] = image, 32
    return out


if __name__ == '__main__':
    import sys
    sheet, x, y, h = Image.new('RGBA', (1720, 1500), (96, 110, 130, 255)), 0, 0, 0
    for name, (image, _) in [p for k in range(PARTS) for p in pictures(k).items()]:
        if name.startswith('data/character') and '/stand/' in name:
            image = image.crop((140, 100, 380, 300))
        elif image.width > 500:
            image = image.resize((image.width // 2, image.height // 2))
        if x + image.width > sheet.width:
            x, y, h = 0, y + h, 0
        sheet.alpha_composite(image.convert('RGBA'), (x, y))
        x, h = x + image.width, max(h, image.height)
    sheet.crop((0, 0, sheet.width, y + h)).save(sys.argv[1])
