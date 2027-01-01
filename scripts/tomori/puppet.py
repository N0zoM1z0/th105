"""The jointed paper puppet every sprite of Kagenui Tomori is a pose of.

Lengths are sprite pixels (two world units each), x points forward, y down and
the ground is y = 0. Angles are degrees; a positive lean tips forward.
"""
from math import atan2, cos, degrees, hypot, radians, sin

import numpy as np
from PIL import Image, ImageChops, ImageDraw

SCALE = 6            # supersampling
LINE = 1.15          # outline width
SIZE = (260, 220)    # canvas; the origin is at CENTER
CENTER = (130, 160)

INK = (34, 14, 26)
SKIN, SKIN_DARK, SKIN_DEEP = (255, 231, 214), (244, 180, 150), (206, 118, 96)
HAIR, HAIR_DARK, HAIR_LIGHT, HAIR_SHINE = (76, 48, 82), (46, 28, 56), (124, 80, 118), (200, 146, 168)
RED, RED_DARK, RED_LIGHT = (196, 36, 46), (134, 18, 38), (236, 92, 78)
BLACK, BLACK_DARK, BLACK_LIGHT = (58, 36, 52), (36, 20, 34), (98, 66, 84)
GOLD, GOLD_DARK, GOLD_LIGHT = (236, 176, 70), (178, 108, 40), (255, 232, 156)
WHITE, WHITE_DARK = (255, 246, 234), (222, 192, 190)
EYE, EYE_LIGHT = (168, 22, 40), (255, 150, 70)
WOOD, WOOD_LIGHT = (150, 92, 54), (226, 172, 108)

UPPER_ARM, FOREARM, THIGH, SHIN = 11.5, 12.0, 21.0, 20.5
HIP, TORSO = 43.5, 20.0

DEFAULT = dict(
    hip=(0.0, HIP), lean=0.0, head=0.0, rot=0.0,
    fore=(5.0, 19.0), rear=(-4.0, 19.5),          # hands, from their shoulders
    front=(5.0, 0.0, 0.0), back=(-5.0, 0.0, 0.0),  # feet: x, height, toe lift
    elbow=-1.0, rear_elbow=-1.0, knee=1.0,
    hair=0.0, curl=0.0, flare=0.0, sway=0.0, sleeve=0.0,
    rod=None, rear_rod=None, eye='open', mouth='calm', lamp=False, arc=None)


def pose(base=None, **changes):
    return {**(base or DEFAULT), **changes}


def blend(a, b, t):
    """The pose t of the way from a to b."""
    out = {}
    for key in a:
        x, y = a[key], b[key]
        if isinstance(x, tuple) and isinstance(y, tuple):
            out[key] = tuple(u + (v - u) * t for u, v in zip(x, y))
        elif isinstance(x, (int, float)) and isinstance(y, (int, float)) and not isinstance(x, bool):
            out[key] = x + (y - x) * t
        else:
            out[key] = x if t < 0.5 else y
    return out


def turn(point, angle, about=(0, 0)):
    c, s = cos(radians(angle)), sin(radians(angle))
    x, y = point[0] - about[0], point[1] - about[1]
    return about[0] + x * c - y * s, about[1] + x * s + y * c


def joint(root, target, upper, lower, bend):
    """Two-bone reach: the middle joint and the reached end."""
    dx, dy = target[0] - root[0], target[1] - root[1]
    length = max(1e-3, hypot(dx, dy))
    reach = min(max(length, abs(upper - lower) + 0.5), upper + lower - 0.05)
    end = root[0] + dx * reach / length, root[1] + dy * reach / length
    cosine = (upper ** 2 + reach ** 2 - lower ** 2) / (2 * upper * reach)
    angle = degrees(np.arccos(np.clip(cosine, -1, 1)))
    direction = degrees(atan2(dy, dx)) - bend * angle
    return (root[0] + upper * cos(radians(direction)), root[1] + upper * sin(radians(direction))), end


def smooth(points, closed=True, steps=6):
    """Catmull-Rom through the points; a repeated point is a corner."""
    out, n = [], len(points)
    for i in range(n if closed else n - 1):
        p0, p1, p2, p3 = (points[(i + k) % n] if closed else points[min(max(i + k, 0), n - 1)]
                          for k in (-1, 0, 1, 2))
        if p1 == p2:
            continue
        for s in range(steps):
            t = s / steps
            out.append(tuple(0.5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t
                                    + (3 * b - a - 3 * c + d) * t ** 3)
                             for a, b, c, d in zip(p0, p1, p2, p3)))
    if not closed:
        out.append(points[-1])
    return out


def limb(a, b, wa, wb, middle=None):
    """Outline of a tapered limb."""
    dx, dy = b[0] - a[0], b[1] - a[1]
    length = max(hypot(dx, dy), 1e-3)
    nx, ny = -dy / length, dx / length
    wm = middle if middle is not None else (wa + wb) / 2
    m = (a[0] + b[0]) / 2, (a[1] + b[1]) / 2
    return [(a[0] + nx * wa, a[1] + ny * wa), (m[0] + nx * wm, m[1] + ny * wm),
            (b[0] + nx * wb, b[1] + ny * wb), (b[0] - nx * wb, b[1] - ny * wb),
            (m[0] - nx * wm, m[1] - ny * wm), (a[0] - nx * wa, a[1] - ny * wa)]


class Canvas:
    def __init__(self, size=SIZE, center=CENTER, scale=SCALE, place=lambda p: p):
        self.scale, self.center, self.place, self.size = scale, center, place, size
        self.image = Image.new('RGBA', (size[0] * scale, size[1] * scale), INK + (0,))
        self.draw = ImageDraw.Draw(self.image)

    def at(self, points):
        s, (cx, cy) = self.scale, self.center
        return [((x + cx) * s, (y + cy) * s) for x, y in map(self.place, points)]

    def part(self, points, fill, shades=(), line=LINE, ink=INK, curved=True, closed_line=True):
        outline = self.at(smooth(points) if curved else points)
        width = max(1, round(line * self.scale))
        if line:
            loop = outline + outline[:2] if closed_line else outline
            self.draw.line(loop, ink + (255,), width * 2 - 1, 'curve')
        self.draw.polygon(outline, fill + (255,))
        if shades:
            xs, ys = [p[0] for p in outline], [p[1] for p in outline]
            box = (max(0, int(min(xs)) - 1), max(0, int(min(ys)) - 1),
                   min(self.image.width, int(max(xs)) + 2), min(self.image.height, int(max(ys)) + 2))
            size = box[2] - box[0], box[3] - box[1]
            if min(size) <= 0:
                return
            clip = Image.new('L', size)
            ImageDraw.Draw(clip).polygon([(x - box[0], y - box[1]) for x, y in outline], 255)
            for shape, color, *straight in shades:
                mask = Image.new('L', size)
                inner = self.at(shape if straight else smooth(shape))
                ImageDraw.Draw(mask).polygon([(x - box[0], y - box[1]) for x, y in inner], 255)
                self.image.paste(color + (255,), box[:2], ImageChops.multiply(mask, clip))

    def stroke(self, points, color, width, curved=True):
        line = self.at(smooth(points, False) if curved and len(points) > 2 else points)
        self.draw.line(line, color + (255,), max(1, round(width * self.scale)), 'curve')

    def dot(self, center, radius, color, ink=None):
        (x, y), = self.at([center])
        for r, c in ((radius + LINE * 0.7, ink), (radius, color)):
            if c:
                r *= self.scale
                self.draw.ellipse((x - r, y - r, x + r, y + r), c + (255,))

    def finish(self, hard=True, zoom=1):
        """Down to sprite pixels, or zoom times their size; a hard edge suits
        the one-bit alpha."""
        pixels = np.asarray(self.image, np.float32)
        h, w, step = self.size[1] * zoom, self.size[0] * zoom, self.scale // zoom
        pixels = pixels.reshape(h, step, w, step, 4)
        alpha = pixels[..., 3:] / 255
        cover = alpha.mean((1, 3))
        color = (pixels[..., :3] * alpha).sum((1, 3)) / np.maximum(alpha.sum((1, 3)), 1e-3)
        alpha = np.where(cover > 0.42, 255, 0) if hard else cover * 255
        return Image.fromarray(np.concatenate([color, alpha], -1).clip(0, 255).astype(np.uint8))


def rivet(c, point, radius=1.15):
    c.dot(point, radius, GOLD)
    c.dot((point[0] - 0.3, point[1] - 0.3), radius * 0.45, GOLD_LIGHT)


def draw_leg(c, hip, foot, toe, bend, rear):
    ankle = foot[0] - 1.2, foot[1] - 3.2
    knee, ankle = joint(hip, ankle, THIGH, SHIN, bend)
    dark = rear
    skin, skin_shade = (SKIN_DARK, SKIN_DEEP) if dark else (SKIN, SKIN_DARK)
    sock, sock_light = (BLACK_DARK, BLACK) if dark else (BLACK, BLACK_LIGHT)
    c.part(limb(hip, knee, 4.6, 3.1, 4.3), skin,
           [(limb((hip[0] - 3.2, hip[1]), (knee[0] - 2.6, knee[1]), 2.4, 1.6), skin_shade)])
    top = hip[0] + (knee[0] - hip[0]) * 0.8, hip[1] + (knee[1] - hip[1]) * 0.8
    c.part(limb(top, knee, 3.5, 3.2, 3.4), sock)
    c.part(limb(knee, ankle, 3.2, 1.7, 3.1), sock,
           [(limb((knee[0] + 1.3, knee[1]), (ankle[0] + 0.7, ankle[1]), 0.9, 0.5), sock_light)])
    c.stroke(limb(top, (top[0] + (knee[0] - top[0]) * 0.1, top[1] + (knee[1] - top[1]) * 0.1),
                  3.6, 3.6)[::5], RED_LIGHT if not dark else RED, 1.4, False)
    angle = -toe
    sole = lambda x, y: turn((ankle[0] + x, ankle[1] + y), angle, ankle)
    c.part([sole(-2.6, -0.8), sole(1.5, -1.2), sole(6.6, 1.4), sole(6.8, 2.4), sole(-3.0, 2.4)],
           RED_DARK if dark else RED, [([sole(-2.6, 1.2), sole(7, 1.2), sole(7, 3), sole(-3, 3)],
                                       BLACK_DARK, 1)], curved=False)
    c.part([sole(-2.9, 2.0), sole(6.9, 2.0), sole(6.1, 3.5), sole(-2.3, 3.5)], GOLD_DARK if dark else GOLD,
           curved=False, line=0.8)
    if not dark:
        rivet(c, knee, 1.25)
    return knee, ankle


def draw_arm(c, shoulder, hand, bend, sway, rear, rod, lamp):
    elbow, wrist = joint(shoulder, (shoulder[0] + hand[0], shoulder[1] + hand[1]), UPPER_ARM, FOREARM, bend)
    cloth, shade, light = (RED_DARK, BLACK_DARK, RED) if rear else (RED, RED_DARK, RED_LIGHT)
    dx, dy = (wrist[0] - elbow[0]) / FOREARM, (wrist[1] - elbow[1]) / FOREARM
    tip = wrist[0] + dx * 2.4, wrist[1] + dy * 2.4
    if rod:
        angle, length = rod[0], rod[1]
        vx, vy = cos(radians(angle)), sin(radians(angle))
        a, b = (tip[0] - vx * 7, tip[1] - vy * 7), (tip[0] + vx * length, tip[1] + vy * length)
        c.stroke([a, b], INK, 3.0, False)
        c.stroke([a, b], WOOD, 1.5, False)
        c.stroke([(tip[0], tip[1]), b], WOOD_LIGHT, 0.7, False)
        c.dot(b, 1.1, RED_LIGHT, INK)
        c.dot(a, 0.9, GOLD, INK)
    # A hanging furisode sleeve: gravity and the sway decide where the pouch is.
    drop = 14.0 - 3.0 * abs(dx) * (1 if dy < 0 else 0)
    hx, hy = sin(radians(-sway)) * drop, cos(radians(sway)) * drop
    back = elbow[0] - dx * 2.0, elbow[1] - dy * 2.0
    mouth = wrist[0] - dx * 1.2, wrist[1] - dy * 1.2
    nx, ny = (-dy, dx)
    if ny < 0:
        nx, ny = -nx, -ny
    top_m, top_b = (mouth[0] - nx * 2.6, mouth[1] - ny * 2.6), (back[0] - nx * 3.3, back[1] - ny * 3.3)
    low_m = mouth[0] + nx * 2.0 + hx + dx * 1.0, mouth[1] + ny * 2.0 + hy
    low_b = back[0] + nx * 2.0 + hx * 0.8 + dx * 2.5, back[1] + ny * 2.0 + hy * 0.72
    c.part(limb(wrist, tip, 1.7, 1.9, 2.1), SKIN_DARK if rear else SKIN, line=1.0)
    c.part([top_b, top_m, top_m, low_m, low_m, low_b], cloth, [
        ([back, mouth, low_m, low_b], shade if rear else RED),
        ([(top_b[0] + hx * .5, top_b[1] + hy * .55), (low_m[0] - dx * 7, low_m[1] - 4.5),
          (low_m[0], low_m[1] + 1), (low_b[0] - 2, low_b[1] + 2)], shade),
        (limb(low_m, top_m, 2.0, 1.5), BLACK if rear else BLACK_LIGHT),
        (limb((low_m[0] - dx * 2.6, low_m[1] - 1), (top_m[0] - dx * 2.2, top_m[1]), .55, .5), GOLD_DARK if rear else GOLD)])
    c.part(limb(shoulder, elbow, 3.9, 3.4, 3.9), cloth,
           [(limb((shoulder[0] + 1.3, shoulder[1]), (elbow[0] + 1.0, elbow[1]), 1.1, .9), light)])
    if not rear:
        rivet(c, elbow)
        rivet(c, (shoulder[0], shoulder[1] + 0.3), 1.3)
    if lamp:
        draw_lantern(c, (tip[0], tip[1]), 0.62)
    return wrist, tip, elbow


def draw_lantern(c, grip, size=1.0):
    """A paper lantern hanging from grip."""
    gx, gy = grip
    s = size
    c.stroke([grip, (gx, gy + 4 * s)], INK, 1.2, False)
    top, low = gy + 5 * s, gy + 27 * s
    c.part([(gx - 6 * s, top), (gx + 6 * s, top), (gx + 6 * s, top + 3 * s), (gx - 6 * s, top + 3 * s)],
           BLACK, curved=False)
    body = [(gx - 6 * s, top + 3 * s), (gx - 10.5 * s, top + 8 * s), (gx - 10.5 * s, low - 7 * s),
            (gx - 6 * s, low - 2 * s), (gx + 6 * s, low - 2 * s), (gx + 10.5 * s, low - 7 * s),
            (gx + 10.5 * s, top + 8 * s), (gx + 6 * s, top + 3 * s)]
    c.part(body, (255, 178, 84), [
        ([(gx - 7 * s, top + 5 * s), (gx + 7 * s, top + 5 * s), (gx + 7 * s, low - 4 * s), (gx - 7 * s, low - 4 * s)],
         (255, 218, 132)),
        ([(gx - 3.5 * s, top + 8 * s), (gx + 3.5 * s, top + 8 * s), (gx + 3.5 * s, low - 7 * s), (gx - 3.5 * s, low - 7 * s)],
         (255, 248, 210))])
    for k in range(1, 4):
        y = top + 3 * s + k * 4.2 * s
        c.stroke([(gx - 9.6 * s, y), (gx, y + 1.1 * s), (gx + 9.6 * s, y)], (212, 92, 44), 0.7)
    c.part([(gx - 6 * s, low - 2 * s), (gx + 6 * s, low - 2 * s), (gx + 5 * s, low), (gx - 5 * s, low)],
           BLACK, curved=False)
    c.stroke([(gx, low), (gx, low + 6 * s)], RED, 1.4, False)


def draw_back_hair(c, head, origin, swing, curl):
    """Long straight hair, a chain that trails the movement."""
    base = lambda x, y: turn((origin[0] + x, origin[1] + y), head, origin)
    left, right = [], []
    x, y = base(-5.5, 0)
    angle = 90 - swing * 0.35 + head * 0.35
    for i, (length, width) in enumerate(((9, 10.5), (10, 10.5), (10, 9.5), (10, 7.5), (8, 2.8))):
        nx, ny = -sin(radians(angle)), cos(radians(angle))
        left.append((x + nx * width, y + ny * width))
        right.append((x - nx * width * .82, y - ny * width * .82))
        x, y = x + cos(radians(angle)) * length, y + sin(radians(angle)) * length
        angle -= swing * 0.28 + curl * 0.3
    tips = [(x, y)]
    shape = left + tips + right[::-1]
    mid = [((a[0] * .35 + b[0] * .65), (a[1] * .35 + b[1] * .65)) for a, b in zip(left, right)]
    c.part(shape, HAIR_DARK, [(mid + tips + right[::-1], HAIR)])
    for t in (.25, .5, .75):
        strand = [(a[0] * t + b[0] * (1 - t), a[1] * t + b[1] * (1 - t)) for a, b in zip(left, right)]
        c.stroke(strand[1:] + [(x, y)], INK if t == .5 else HAIR_LIGHT, 0.55)


def draw_mask(c, place):
    """The fox mask she wears on the side of her head."""
    p = lambda x, y: place(*turn((-9 + (x + 8) * .8, -8.5 + (y + 11) * .8), -24, (-9, -8.5)))
    c.part([p(-15, -10), p(-16, -20), p(-16, -20), p(-10.5, -15.5), p(-6, -15.5), p(-1.5, -20.5), p(-1.5, -20.5),
            p(-1.5, -11), p(-5.5, -4.5), p(-8.5, -2.8), p(-8.5, -2.8), p(-12.5, -5)], WHITE,
           [([p(-17, -21), p(-12, -16), p(-12, -3), p(-17, -4)], WHITE_DARK)])
    c.stroke([p(-14.6, -16.5), p(-13.4, -13)], RED, 1.5)
    c.stroke([p(-2.7, -17), p(-3.6, -13.5)], RED, 1.5)
    c.stroke([p(-13, -10.2), p(-11, -9), p(-9.6, -9.6)], INK, 1.0)
    c.stroke([p(-6.6, -9.8), p(-5, -9.2), p(-3.2, -10.8)], INK, 1.0)
    c.stroke([p(-8.3, -14.2), p(-8.3, -11.6)], RED, 1.1)
    c.dot(p(-8.3, -4.6), 0.8, INK)
    c.stroke([p(-13, -7.4), p(-10.8, -6.6)], RED_LIGHT, 0.7)
    c.stroke([p(-5.6, -6.8), p(-3.4, -7.8)], RED_LIGHT, 0.7)


def draw_head(c, neck, angle, swing, eye, mouth):
    origin = neck[0] + 1.0 + sin(radians(angle)) * 3, neck[1] - 12.5
    p = lambda x, y: turn((origin[0] + x, origin[1] + y), angle, origin)
    c.part(limb((neck[0], neck[1] + 2), p(0.5, 8), 2.4, 2.4), SKIN_DARK, line=0.8)
    # Skull hair, then the face, then the fringe.
    c.part([p(-13.2, 1), p(-13.6, -7), p(-8.5, -14.2), p(0.5, -16.4), p(8.6, -13.5), p(12.4, -6.5), p(11.6, 0),
            p(2, 6), p(-8, 9)], HAIR, [([p(-15, 10), p(-15, -4), p(-9, -1), p(-6, 10)], HAIR_DARK)])
    c.part([p(-6, -7), p(7, -9), p(11.2, -4), p(11.5, 1.5), p(10.6, 5.8), p(6.8, 9.8), p(6.0, 10), p(1.5, 8.8), p(-4, 4.5)],
           SKIN, [([p(-7, -8), p(12, -8), p(12.5, -2.6), p(1, -1.2), p(-1.6, 9), p(-7, 9)], SKIN_DARK)], line=0.95)
    if eye == 'open':
        for x, w in ((3.7, 2.7), (9.7, 1.6)):
            c.part([p(x - w, .2), p(x, -2.2), p(x + w, .2), p(x + w * .92, 4.4), p(x, 6.4), p(x - w * .92, 4.4)], WHITE, line=0)
            c.part([p(x - w * .55, .2), p(x + .15, -1.8), p(x + w * .9, .2), p(x + w * .82, 4.2), p(x + .1, 6.1), p(x - w * .48, 4.2)], EYE,
                   [([p(x - w, 2.7), p(x + w, 2.7), p(x + w, 7), p(x - w, 7)], EYE_LIGHT, 1)], line=0)
            c.part([p(x - w * .15, .2), p(x + w * .55, .2), p(x + w * .5, 3.4), p(x - w * .1, 3.4)], INK, line=0)
            c.dot(p(x - w * .2, .3), .85, WHITE)
            c.stroke([p(x - w * 1.3, .9), p(x - w * .6, -1.6), p(x + w * .2, -2.3), p(x + w * 1.1, -.6)], INK, 1.35)
    elif eye in ('closed', 'smile'):
        bend = 1.5 if eye == 'closed' else -1.6
        for x, w in ((4.0, 2.5), (9.5, 1.5)):
            c.stroke([p(x - w, 2.4), p(x, 2.4 + bend), p(x + w, 2.2)], INK, 1.15)
    else:  # hurt
        c.stroke([p(1.8, .6), p(5.4, 2.4), p(2.0, 4.4)], INK, 1.15, False)
        c.stroke([p(11, .8), p(8.6, 2.4), p(10.8, 4.0)], INK, 1.05, False)
    c.stroke([p(1.6, 6.4), p(3.8, 6.4)], (255, 150, 130), 1.0, False)
    if mouth == 'open':
        c.part([p(6.2, 6.7), p(8.8, 6.5), p(7.9, 8.6)], RED_DARK, line=0.35)
    else:
        c.stroke([p(6.8, 7.4), p(8.5, 7.3)], SKIN_DEEP, 0.8, False)
    # Hime cut: a straight fringe with a few splits.
    c.part([p(-9, -5), p(-6.5, -13.5), p(1, -16.2), p(8.8, -13.2), p(12.9, -6), p(12.8, -.2), p(12.8, -.2), p(11.2, -2.7), p(9.8, -.6),
            p(9.8, -.6), p(8.1, -3.1), p(6.4, -.5), p(6.4, -.5), p(4.0, -3.2), p(1.8, .3), p(1.8, .3), p(-.5, -2.4), p(-3.4, 2)], HAIR,
           [([p(-6, -8.5), p(1, -11.6), p(8.5, -9.6), p(11.6, -5.5), p(8, -7.2), p(1, -8.8), p(-5, -5.4)], HAIR_LIGHT),
            ([p(-2, -10), p(2, -10.7), p(6.2, -9.5), p(2, -9.3)], HAIR_SHINE)], line=0.95)
    lock = swing * 0.3
    tip = turn(p(-1.6, 15), lock, p(-2.4, -3))
    mid = turn(p(-0.4, 7), lock * .6, p(-2.4, -3))
    c.part([p(-5.4, -4.5), p(-.8, -4), mid, tip, tip, (mid[0] - 4.2, mid[1] + .4)], HAIR,
           [([p(-5.4, -4), p(-3.2, -4), (mid[0] - 2.6, mid[1]), tip, (mid[0] - 5, mid[1])], HAIR_DARK)], line=0.95)
    c.part(limb((mid[0] - 3.6, mid[1] - .7), (mid[0] - .4, mid[1] - .9), 1.1, 1.1), GOLD, line=0.6, curved=False)
    draw_mask(c, p)
    c.stroke([p(-9, -3), turn(p(-10, 5), swing * .5, p(-9, -3)), turn(p(-9, 11), swing * .8, p(-9, -3))], RED, 1.2)
    c.dot(turn(p(-9, 11.5), swing * .8, p(-9, -3)), 1.1, GOLD, INK)


def draw_bow(c, waist, lean, sway):
    p = lambda x, y: turn((waist[0] + x, waist[1] + y), lean, waist)
    tail = lambda x, y: turn(p(x, y), -sway, p(-5, 0))
    for dx in (0, 3.5):
        c.part([p(-5, 0), tail(-9 - dx, 8), tail(-8 - dx, 15 - dx), tail(-8 - dx, 15 - dx), tail(-4 - dx, 14), p(-3, 1)],
               BLACK, [([tail(-9 - dx, 11.5 - dx * .5), tail(-3 - dx, 11.5), tail(-3 - dx, 13), tail(-9 - dx, 13 - dx * .5)], GOLD_DARK, 1)])
    c.part([p(-5, -1), p(-11, -9), p(-17, -9), p(-17.5, -4), p(-12, 0)], BLACK, [
        ([p(-9, -7), p(-15, -8), p(-16, -5), p(-10, -3)], RED_DARK)])
    c.part([p(-5, 0), p(-12, -1), p(-16.5, 2.5), p(-14.5, 6.5), p(-9, 5)], BLACK, [
        ([p(-9, 1), p(-14, 2), p(-13.5, 4.8), p(-9, 3.6)], RED_DARK)])
    c.part([p(-6, -2.5), p(-3, -2.5), p(-3, 2.5), p(-6, 2.5)], RED, line=.9)


def draw_skirt(c, hip, lean, knees, flare, sway, layer):
    """The short kimono skirt; its hem follows the thighs."""
    p = lambda x, y: turn((hip[0] + x, hip[1] + y), lean * .5, hip)
    xs = [k[0] - hip[0] for k in knees]
    length = 14.5 - min(5, abs(max(xs) - min(xs)) * .12) - flare * 0.35
    swing = sin(radians(sway)) * length
    front = max(12.0, max(xs) * .6 + 8.0) + flare * .7
    back = min(-13.0, min(xs) * .6 - 8.0) - flare * .9
    lift_f = max(0, (front - 12) * .5)
    lift_b = max(0, (-back - 13) * .5)
    a, b = p(front - swing * .4, length - lift_f), p(back - swing, length - lift_b)
    wf, wb = p(5.2, -6), p(-5.6, -6)
    mid = (a[0] + b[0]) / 2, (a[1] + b[1]) / 2 + 2.0
    if layer == 'inner':
        c.part([wb, wf, (a[0] - 1, a[1] + 1.4), (a[0] - 1, a[1] + 1.4), (mid[0], mid[1] + 2.0), (b[0] + 1, b[1] + 1.6), (b[0] + 1, b[1] + 1.6)],
               WHITE_DARK)
        return
    hem = lambda t, up: (b[0] + (a[0] - b[0]) * t, b[1] + (a[1] - b[1]) * t + 8 * t * (1 - t) - up)
    q1, q3 = hem(.28, 0), hem(.74, 0)
    c.part([wb, wf, wf, a, a, q3, mid, q1, b, b], RED, [
        ([wb, p(-1, -6), hem(.42, 0), hem(.3, -3), b, (b[0] - 2, b[1])], RED_DARK),
        ([p(2.5, -6), p(4.2, -6), hem(.9, 1), hem(.8, 1)], RED_LIGHT),
        ([hem(-.05, 5.6), hem(.25, 5.3), hem(.5, 5.3), hem(.75, 5.3), hem(1.05, 5.6), hem(1.05, -3), hem(.5, -4), hem(-.05, -3)], BLACK),
    ])
    # The cut-out pattern of the leather, lit from behind.
    c.stroke([hem(t, 5.9) for t in (.02, .25, .5, .75, .98)], GOLD, 0.7)
    for t in (.14, .33, .52, .71, .88):
        x, y = hem(t, 2.6)
        c.part([(x - 1.5, y), (x, y - 1.5), (x + 1.5, y), (x, y + 1.5)], GOLD_LIGHT if t > .4 else GOLD, line=0, curved=False)
    fold = [wf, hem(.64, 0)]
    c.stroke([p(1.6, -5), hem(.62, 6)], RED_DARK, 0.9, False)
    del fold


def draw_torso(c, hip, neck, lean):
    p = lambda x, y: turn((hip[0] + x, hip[1] + y), lean, hip)
    c.part([p(-5.4, -3), p(-5.0, -10), p(-6.4, -17), p(-3.2, -20.4), p(2.6, -20.4), p(6.2, -16.5), p(6.6, -12.5), p(5.2, -3)], RED,
           [([p(-7, -2), p(-7, -20), p(-3.2, -20), p(-1.8, -12), p(-2.4, -2)], RED_DARK),
            ([p(3.6, -18), p(6.6, -16), p(6.6, -11), p(4.4, -12)], RED_LIGHT)])
    c.part([p(-2.2, -21), p(2.6, -21), p(4.4, -15.5), p(1.6, -11.5)], SKIN, line=0)
    c.stroke([p(-2.9, -20.8), p(.6, -14.5), p(2.4, -11)], WHITE, 1.9)
    c.stroke([p(3.2, -20.6), p(5.0, -15.6), p(2.4, -11)], WHITE, 1.5)
    c.stroke([p(-4.1, -20.4), p(-.7, -14), p(1.6, -10.4)], BLACK, 1.2)
    c.part([p(-6.0, -10.4), p(5.8, -10.4), p(5.9, -3.2), p(-6.0, -3.2)], BLACK,
           [([p(1.4, -10.6), p(4.4, -10.6), p(4.4, -3), p(1.4, -3)], BLACK_LIGHT, 1)], curved=False)
    c.stroke([p(-6, -6.8), p(6, -6.8)], GOLD, 1.3, False)
    c.dot(p(3.2, -6.8), 1.5, RED_LIGHT, GOLD_DARK)


def draw_arc(c, center, radius, start, end, width, dx=0.0, dy=0.0):
    """The trail of a swung rod, widest at the rod."""
    cx, cy = center[0] + dx, center[1] + dy
    ring = lambda r, a: (cx + r * cos(radians(a)), cy + r * sin(radians(a)))
    steps = [start + (end - start) * i / 14 for i in range(15)]
    for w, color in ((1.0, RED), (.72, (255, 148, 66)), (.38, GOLD_LIGHT)):
        outer = [ring(radius, a) for a in steps]
        inner = [ring(radius - width * w * (i / 14) ** .8, a) for i, a in enumerate(steps)]
        c.part(outer + inner[::-1], color, line=0, curved=False)
    return [ring(radius, a) for a in steps] + [ring(radius - width, a) for a in steps[7:]]


def draw(values, size=SIZE, center=CENTER, scale=SCALE, zoom=None):
    """Returns the sprite and the named points of the pose, in sprite pixels."""
    v = {**DEFAULT, **values}
    hx, hy = v['hip']
    origin = hx, -hy
    place = (lambda q: turn(q, v['rot'], origin)) if v['rot'] else (lambda q: q)
    c = Canvas(size, center, scale, place)
    lean = v['lean']
    at = lambda x, y: turn((hx + x, -hy + y), lean, origin)
    neck = at(0.4, -TORSO)
    shoulder, rear_shoulder = at(.6, -TORSO + 4.0), at(-2.6, -TORSO + 4.2)
    if v['rot']:
        foot = lambda f: (hx + f[0], -hy + HIP - f[1])
    else:
        foot = lambda f: (f[0], -f[1])
    front, back = foot(v['front']), foot(v['back'])
    hip_f, hip_b = at(1.6, 0), at(-2.0, 0)
    knee_f, _ = joint(hip_f, (front[0] - 1.2, front[1] - 3.2), THIGH, SHIN, v['knee'])
    knee_b, _ = joint(hip_b, (back[0] - 1.2, back[1] - 3.2), THIGH, SHIN, v['knee'])
    draw_back_hair(c, v['head'], (neck[0] + 1, neck[1] - 12.5), v['hair'], v['curl'])
    draw_bow(c, at(-1, -7), lean, v['sway'] * .6)
    rear = draw_arm(c, rear_shoulder, v['rear'], v['rear_elbow'], v['sleeve'], True, v['rear_rod'], False)
    draw_skirt(c, origin, lean, (knee_f, knee_b), v['flare'], v['sway'], 'inner')
    leg_b = draw_leg(c, hip_b, back, v['back'][2], v['knee'], True)
    leg_f = draw_leg(c, hip_f, front, v['front'][2], v['knee'], False)
    draw_torso(c, origin, neck, lean)
    draw_skirt(c, origin, lean, (knee_f, knee_b), v['flare'], v['sway'], 'outer')
    draw_head(c, neck, v['head'], v['hair'], v['eye'], v['mouth'])
    fore = draw_arm(c, shoulder, v['fore'], v['elbow'], v['sleeve'], False, v['rod'], v['lamp'])
    points = dict(hand=fore[1], rear_hand=rear[1], foot=(front[0] + 4, front[1]), rear_foot=(back[0] + 4, back[1]),
                  knee=leg_f[0], rear_knee=leg_b[0], hip=origin, neck=neck, head=at(1, -TORSO - 13))
    for name, key, hand in (('tip', 'rod', fore), ('rear_tip', 'rear_rod', rear)):
        if v[key]:
            angle, length = v[key][0], v[key][1]
            points[name] = (hand[1][0] + cos(radians(angle)) * length, hand[1][1] + sin(radians(angle)) * length)
    if v['arc']:
        points['arc'] = draw_arc(c, shoulder, *v['arc'])
    return c.finish(zoom is None, zoom or 1), {name: [place(p) for p in q] if name == 'arc' else place(q) for name, q in points.items()}
