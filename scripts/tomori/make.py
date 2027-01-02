#!/usr/bin/env python3
"""Draw the shadow-play puppet Kagenui Tomori and write her game files.

    python3 scripts/tomori/make.py ARCHIVE_DIR OUTPUT_DIR [TH123_DIR]

Needs Pillow and NumPy. ARCHIVE_DIR holds th105a.dat, th105b.dat and
th105c.dat. Every picture and sound is made here. Her common actions (walking,
guarding, reeling, ...) take their timing and boxes from Sakuya's .pat in the
archive, so the output is for the player's own copy only. With the folder of
th123a.dat to th123c.dat the select screen files are those of th123, and the
.pat also has the common actions that game added; build-th123.py converts it.
"""
import os
os.environ.setdefault('OMP_NUM_THREADS', '1')  # the work is spread over processes
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')
import importlib.util
import struct
import sys
from multiprocessing import Pool
from pathlib import Path

import numpy as np
from PIL import Image

import sounds
from fx import effects
from portrait import NUMBER, PARTS, pictures
from poses import GROUPS, sprite_pose
from puppet import CENTER, draw

ROOT = Path(__file__).resolve().parents[2]
NAME = 'tomori'

# --- Archive ---------------------------------------------------------------


class Archives:
    """The game's files; a later archive overrides an earlier one."""
    def __init__(self, folder, game='th105'):
        spec = importlib.util.spec_from_file_location('extract', ROOT / 'scripts/extract-patch-data.py')
        self.codec = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(self.codec)
        self.files = {}
        for letter in 'abc':
            file = open(folder / f'{game}{letter}.dat', 'rb')
            count, size = struct.unpack('<HI', file.read(6))
            index, at = self.codec.index_cipher(file.read(size)), 0
            for _ in range(count):
                offset, length, name_size = struct.unpack_from('<IIB', index, at)
                at += 9 + name_size
                name = index[at - name_size:at].decode('cp932', 'replace').replace('\\', '/').lower()
                self.files[name] = file, offset, length

    def read(self, name):
        file, offset, length = self.files[name]
        file.seek(offset)
        return self.codec.file_cipher(file.read(length), offset)


def parse_pat(data):
    """Returns (names, {action: [(clash, rank, loop, frames)]}, aliases)."""
    blend, tail = (16, 30) if data[0] == 5 else (14, 0)  # version 5 is th123's
    count, = struct.unpack_from('<h', data, 1)
    names = [data[3 + 128 * i:131 + 128 * i].split(b'\0')[0].decode('latin1').split('.')[0] for i in range(count)]
    at, actions, aliases, current = 7 + 128 * count, {}, {}, None
    while at < len(data):
        key, = struct.unpack_from('<i', data, at)
        at += 4
        if key == -1:
            alias, target = struct.unpack_from('<2i', data, at)
            aliases[alias] = target
            at += 8
            continue
        if key != -2:
            current = actions[key] = []  # the loader keeps the last definition too
        *head, frame_count = struct.unpack_from('<hhBi', data, at)
        at += 9
        frames = []
        for _ in range(frame_count):
            texture, *rect, _, _, duration, style = struct.unpack_from('<i6hHB', data, at)
            at += 19 + (blend if style == 2 else 0)
            values = struct.unpack_from('<20h', data, at)
            modifier, state, attack = struct.unpack_from('<BII', data, at + 40)
            at += 49
            boxes = []
            for _ in range(3):
                boxes.append([])
                number = data[at]
                at += 1
                for _ in range(number):
                    boxes[-1].append(struct.unpack_from('<4i', data, at))
                    at += 16
                    if len(boxes) == 3:
                        at += 1 + 16 * data[at]
            at += tail
            frames.append(dict(image=names[texture], duration=duration, values=values, modifier=modifier, state=state,
                               attack=attack, body=boxes[0], hurt=boxes[1], hit=boxes[2]))
        current.append((*head, frames))
    return actions, aliases


# --- Images ----------------------------------------------------------------


def power_of_two(n):
    return 1 << max(4, (n - 1).bit_length())


def draw_sprite(key):
    name, index = key
    image, points = draw(sprite_pose(name, index))
    left, top, right, bottom = image.getbbox()
    left, top = max(0, left - 1), max(0, top - 1)
    points = {k: v if k == 'arc' else [v] for k, v in points.items()}
    return np.asarray(image.crop((left, top, right + 1, bottom + 1))), (CENTER[0] - left, CENTER[1] - top), points


def padded(pixels):
    h, w = pixels.shape[:2]
    out = np.zeros((power_of_two(h), power_of_two(w), *pixels.shape[2:]), np.uint8)
    out[:h, :w] = pixels
    return out


def cv2_color(image, bits=32):
    pixels = np.asarray(image.convert('RGBA'))[..., [2, 1, 0, 3]]
    return struct.pack('<BIIII', bits, image.width, image.height, image.width, 0) + pixels.tobytes()


def cv2_indexed(indices):
    h, w = indices.shape
    return struct.pack('<BIIII', 8, w, h, w, 0) + indices.tobytes()


def palette_file(colors):
    r, g, b = (colors[:, k].astype(np.uint16) >> 3 for k in range(3))
    words = (r << 10 | g << 5 | b | 0x8000).astype('<u2')
    words[0] = 0
    return b'\x10' + words.tobytes()


def moonlit(colors):
    """The second palette: violet and silver instead of red and gold."""
    out = colors.astype(np.float32).copy()
    r, g, b = out[:, 0].copy(), out[:, 1].copy(), out[:, 2].copy()
    warm = np.clip((r - np.maximum(g, b)) / 90, 0, 1)
    skin = (r > 225) & (g > 150)
    warm[skin] = 0
    grey = .35 * r + .45 * g + .2 * b
    violet = np.stack([grey * .75 + 18, grey * .72 + 8, r * .78 + 40], 1)
    out[:, :3] = out[:, :3] * (1 - warm[:, None]) + violet * warm[:, None]
    return out.clip(0, 255).astype(np.uint8)


def quantize(sprites):
    """One palette for all body sprites: entry 0 is transparent. The palette
    file has five bits a channel, so match colours at that depth."""
    code = lambda pixels: (pixels[..., 0].astype(np.int32) >> 3 << 10) | (pixels[..., 1].astype(np.int32) >> 3 << 5) | pixels[..., 2] >> 3
    counts = np.zeros(1 << 15, np.int64)
    for s in sprites:
        counts += np.bincount(code(s)[s[..., 3] > 0], minlength=1 << 15)
    used = np.flatnonzero(counts)
    colors = np.stack([used >> 10, used >> 5 & 31, used & 31], 1).astype(np.uint8) * 8 + 4
    weight = np.ceil(counts[used] ** .6).astype(int)  # rare tones still get entries
    strip = np.repeat(colors, weight, 0)
    table = Image.fromarray(strip[None]).quantize(255, Image.Quantize.MEDIANCUT, kmeans=2)
    palette = np.array(table.getpalette()[:765], np.uint8).reshape(-1, 3)
    palette = np.concatenate([np.zeros((1, 3), np.uint8), palette, np.zeros((255 - len(palette), 3), np.uint8)])
    distance = ((colors[:, None].astype(np.int32) - palette[None, 1:].astype(np.int32)) ** 2 * [3, 5, 2]).sum(-1)
    nearest = np.zeros(1 << 15, np.uint8)
    nearest[used] = distance.argmin(1) + 1
    return [np.where(s[..., 3] > 0, nearest[code(s)], 0).astype(np.uint8) for s in sprites], palette


# --- Actions ---------------------------------------------------------------

STAND, CROUCH, AIR, GUARD, CANCEL, COUNTER, GRAZE = 1, 2, 4, 0x10, 0x20, 0x40, 0x400
MELEE_IMMUNE, SHOT_IMMUNE = 0x2000, 0x4000
CLASHES, ROTATES = 0x1000000, 0xC00000  # a shot's hit boxes are its hurt boxes; they turn with it
BODY = {STAND: (-20, -181, 20, -1), CROUCH: (-20, -100, 20, -1), AIR: (-20, -158, 20, -60)}
HURT = {STAND: (-29, -190, 29, -1), CROUCH: (-29, -118, 29, -1), AIR: (-32, -176, 32, -40)}

HIT, SHOT_STRONG = 0x400, 0x1000
MID, HIGH, LOW, AIR_HIT = 0x4002 | HIT, 0x8002 | HIT, 0x8004 | HIT, 0x200A | HIT
SHOT = 0x41000E | HIT
SPELL = 0x41100E | HIT


def attack(damage, rate=920, spirit=200, untech=40, limit=10, stop=10, gain=60, air=71, ground=0, vx=800, vy=800,
           sound=2, spark=2, level=1, modifier=0, flags=MID, chip=0, guard_stop=None, stop_self=None):
    """The 20 attack words of a frame, then the combo modifier and the flags."""
    guard_stop = stop if guard_stop is None else guard_stop
    own = stop if stop_self is None else stop_self
    return ((damage, rate, chip, spirit, untech, 100, limit, own, stop, own, guard_stop, gain, gain * 3 // 4, air,
             ground, vx, vy, sound, spark, level), modifier, flags)


NO_ATTACK = (0,) * 20, 0, 0


def frame(image, duration, state=0, hit=None, boxes=(), body=None, hurt=(), blend=None, color=0xFFFFFFFF, scale=200,
          turn=0):
    return dict(image=image, duration=duration, state=state, values=(hit or NO_ATTACK)[0],
                modifier=(hit or NO_ATTACK)[1], attack=(hit or NO_ATTACK)[2], body=body or [], hurt=list(hurt),
                hit=[tuple(map(int, b)) for b in boxes], blend=blend, color=color, scale=scale, turn=turn)


def stance(state):
    return next(s for s in (STAND, CROUCH, AIR) if state & s)


def act(name, *steps):
    """Steps are (sprite number, duration, state flags[, attack, boxes])."""
    out = []
    for number, duration, state, *hit in steps:
        where = stance(state)
        out.append(frame(f'{name}{number:03}', duration, state, *hit, body=[BODY[where]], hurt=[HURT[where]]))
    return out


# What stands in for a sprite of the source that she has no drawing of.
STAND_INS = {
    'attackAa': ('jab', 0), 'attackBc': ('wheel', -1), 'spellCall': ('raise', 0), 'attackCa': ('finish', 1),
    'shotCa': ('finish', 0), 'spellAa': ('cast', 0), 'spellBa': ('cast', 0), 'spellDa': ('seal', 0), 'objectEb': ('invin', 0),
}


ADDED_IN_TH123 = (112, 113, 114, 217, 697, 698, 770)


def own_name(source, action):
    group, number = source.rstrip('0123456789'), int(source[-3:])
    if group == 'dashFront' and number in (4, 5) and action in (202, 206, 214, 226):
        return f'dashAirLoop{number - 4:03}'
    if group == 'spellCall' and number >= 9:
        return f'raise{(4, 5, 6, 7)[number - 9]:03}'
    if group == 'attackAa' and number == 7:
        return 'finish010'
    if group in GROUPS:
        if number >= GROUPS[group][0]:
            raise SystemExit(f'{source} has no drawing')
        return source
    group, first = STAND_INS[group]
    count = GROUPS[group][0]
    return f'{group}{min(count - 1, number + first) if first >= 0 else count - 1:03}'


def common_actions(archives, modern):
    actions, aliases = parse_pat(archives.read('data/character/sakuya/sakuya.pat'))
    if modern:
        newer, _ = parse_pat(modern.read('data/character/sakuya/sakuya.pat'))
        actions.update({action: newer[action] for action in ADDED_IN_TH123})
    kept = {}
    for action, sequences in actions.items():
        if action < 300 or 690 <= action < 700 or 700 <= action < 710 or 789 <= action < 798 or action in (799, 999) or (
                modern and action in ADDED_IN_TH123):
            kept[action] = [(clash, rank, loop, [
                dict(f, image=own_name(f['image'], action), blend=None, color=0, scale=200, turn=0) for f in frames])
                for clash, rank, loop, frames in sequences]
    return kept, {a: t for a, t in aliases.items() if t in kept and a < 800}


def around(points, *names, pad=8):
    """A box in stage units around named points of a pose."""
    spots = [p for name in names for p in points.get(name, [])]
    xs, ys = [p[0] for p in spots], [p[1] for p in spots]
    return tuple(round(v) for v in (2 * min(xs) - pad, 2 * min(ys) - pad, 2 * max(xs) + pad, 2 * max(ys) + pad))


def melee(points):
    """Her normal attacks. The boxes follow the drawn rods and trails."""
    P = lambda sprite: points[sprite]
    arc = lambda sprite, *more: [around(P(sprite), 'arc', 'hand', *more)]
    light = dict(untech=15, limit=0, spirit=0, rate=980, gain=40, vx=600, vy=1000, sound=1, spark=1, level=0)
    heavy = dict(untech=60, limit=40, gain=120, sound=3, spark=3, level=2)
    S, C, A, X, K = STAND, CROUCH, AIR, CANCEL, COUNTER
    jab = attack(220, **light, flags=0x6006)
    thrust = attack(480, 920, sound=2, spark=2, flags=0x4403)
    sweep = attack(480, 920, vx=200, vy=600, flags=0x8405)
    smash = attack(950, 850, **heavy, air=72, ground=72, vx=300, vy=1600, modifier=1, flags=0x8404)
    rise1 = attack(420, 900, limit=30, air=71, ground=71, vx=500, vy=1600, sound=6, modifier=1, flags=0x2402)
    rise2 = attack(560, 900, untech=60, limit=10, air=77, ground=77, vx=500, vy=1900, sound=8, spark=3, level=2, modifier=1, flags=0x2402)
    run = attack(550, 900, vx=1300, vy=800, flags=0x4403)
    wheel = attack(480, 900, vx=1000, vy=800, flags=AIR_HIT)
    lance = attack(880, 850, **heavy, air=74, ground=74, vx=2450, vy=1000, modifier=2, flags=AIR_HIT)
    pierce = attack(900, 800, **heavy, air=88, ground=88, vx=2000, vy=-2600, modifier=2, flags=AIR_HIT)
    crown = attack(880, 850, **heavy, air=77, ground=77, vx=600, vy=2250, modifier=1, flags=AIR_HIT)
    finish = attack(900, 800, **heavy, air=74, ground=74, vx=3000, vy=1250, modifier=2, flags=0x4402)
    foot = around(P('finish003'), 'arc', 'foot', 'knee', pad=14)
    long = lambda sprite: [around(P(sprite), 'hand', 'tip', pad=18)]
    actions = {
        300: (10, 20, act('jab', (0, 2, S), (1, 2, S), (2, 3, S | X, jab, arc('jab002', 'tip')), (3, 2, S | X), (4, 2, S | X), (5, 2, S | X), (6, 2, S | X))),
        320: (10, 20, act('jab2', (0, 2, S), (1, 2, S), (2, 3, S | X, jab, arc('jab2002', 'rear_tip')), (3, 2, S | X), (4, 2, S | X), (5, 2, S | X), (6, 2, S | X))),
        301: (10, 20, act('thrust', (0, 2, S | K), (1, 3, S | K), (2, 3, S | K), (3, 2, S | K), (4, 3, S | K | X, thrust, long('thrust004')),
                          (5, 4, S | X), (6, 4, S | X), (7, 4, S | X), (8, 3, S | X))),
        321: (10, 30, act('thrust', (0, 2, S | K), (1, 2, S | K), (2, 2, S | K), (3, 2, S | K), (4, 3, S | K | X, thrust, long('thrust004')),
                          (5, 3, S | X), (6, 3, S | X), (7, 3, S | X), (8, 3, S | X))),
        322: (10, 100, act('finish', (0, 3, S | K), (1, 3, S | K), (2, 5, S | K), (3, 4, S | K | X, finish, [foot]), (4, 8, S | X),
                           (5, 3, S | X), (6, 3, S | X), (7, 3, S | X), (8, 3, S | X), (9, 3, S | X), (10, 3, S | X))),
        302: (20, 30, act('smash', (0, 3, S | K), (1, 3, S | K), (2, 4, S | K), (3, 4, S | K), (4, 4, S | K), (5, 2, S | K | X, smash, arc('smash005', 'tip')),
                          (6, 3, S | K | X, smash, arc('smash006', 'tip', 'foot')), (7, 8, S | X), (8, 4, S | X), (9, 4, S | X), (10, 4, S | X))),
        303: (10, 20, act('sweep', (0, 2, C | K), (1, 3, C | K), (2, 3, C | K), (3, 2, C | K | X, sweep, arc('sweep003', 'tip')),
                          (4, 3, C | K | X, sweep, arc('sweep004', 'tip')), (5, 4, C | X), (6, 3, C | X), (7, 3, C | X), (8, 3, C | X))),
        304: (20, 50, act('rise', (0, 2, S | K), (1, 3, S | K), (2, 3, S | K), (3, 3, A | K | X, rise1, arc('rise003', 'tip')), (4, 3, A | K | X, rise2, arc('rise004', 'tip')),
                          (5, 3, A | X, rise2, arc('rise005')), (6, 4, A | X), (7, 5, A | X), (8, 5, A | X), (9, 60, A | X))),
        305: (20, 50, act('slide', (0, 3, S | K), (1, 2, S | K), (2, 2, S | K), (3, 3, S | K | X, run, long('slide003')), (4, 4, S | K | X, run, long('slide004')),
                          (5, 5, S | X), (6, 4, S | X), (7, 4, S | X))),
        306: (10, 20, act('wheel', (0, 3, A | K), (1, 2, A | K | X, wheel, arc('wheel001', 'tip')), (2, 3, A | K | X, wheel, arc('wheel002', 'tip')),
                          (3, 3, A | X, wheel, arc('wheel003', 'tip')), (4, 6, A | X), (5, 4, A | X), (6, 4, A | X), (7, 4, A | X))),
        307: (20, 30, act('lance', (0, 3, A | K), (1, 4, A | K), (2, 3, A | K), (3, 3, A | K | X, lance, long('lance003')), (4, 4, A | X, lance, long('lance004')),
                          (5, 12, A | X), (6, 6, A | X), (7, 5, A | X))),
        308: (20, 30, act('pierce', (0, 3, A | K), (1, 3, A | K), (2, 3, A | K), (3, 3, A | K | X, pierce, [around(P('pierce003'), 'hand', 'tip', 'rear_tip', pad=22)]),
                          (4, 14, A | X, pierce, [around(P('pierce004'), 'hand', 'tip', 'rear_tip', pad=22)]), (5, 5, A | X), (6, 5, A | X), (7, 5, A | X))),
        309: (20, 30, act('crown', (0, 3, A | K), (1, 3, A | K), (2, 3, A | K), (3, 3, A | K | X, crown, arc('crown003', 'tip')), (4, 4, A | K | X, crown, arc('crown004', 'tip')),
                          (5, 10, A | X), (6, 5, A | X), (7, 5, A | X))),
    }
    dive = [(round(l), t, r, b) for l, t, r, b in [around(P('pierce004'), 'hand', 'tip', 'rear_tip', pad=30)]]
    out = {k: [(g, w, 0, f)] for k, (g, w, f) in actions.items()}
    drill = attack(350, 960, untech=40, limit=10, stop=5, gain=40, air=71, ground=71, vx=500, vy=1000, sound=6, flags=0x200E)
    out[310] = [(50, 50, 0, act('pierce', (0, 3, A | K), (1, 3, A | K), (2, 4, A | K))),
                (50, 50, 1, act('pierce', (3, 4, A | K, drill, dive), (4, 4, A | K, drill, dive))),
                (50, 50, 0, act('pierce', (5, 6, A | X), (6, 6, A | X), (7, 6, A | X)))]
    return out


def casting():
    """Shots, skills and spell cards: what her body does."""
    S, C, A, X, K, G = STAND, CROUCH, AIR, CANCEL, COUNTER, GRAZE
    M, B = MELEE_IMMUNE, SHOT_IMMUNE
    shot = lambda name, state, ready, hold, end, count: act(name, *[(i, ready, state | K) for i in range(3)], *[(i, hold, state | K | (X if i > 3 else 0)) for i in range(3, 7)],
                                                            *[(i, end, state | X) for i in range(7, count)])
    flag = lambda frames, state, first, last: [dict(f, state=f['state'] | (state if first <= i < last else 0)) for i, f in enumerate(frames)]
    out = {}
    for base, gate in ((400, (30, 40)), (410, (40, 50))):
        slow = base == 410
        ready, hold, end = (4, 4, 3) if slow else (3, 4, 2)
        out[base] = out[base + 1] = [(*gate, 0, shot('cast', S, ready, hold, end, 10))]
        out[base + 2] = [(*gate, 0, shot('castUp', S, ready, hold, end, 10))]
        out[base + 4] = out[base + 5] = [(*gate, 0, shot('castAir', A, ready, hold, end + 1, 8))]
        out[base + 6] = [(*gate, 0, shot('castAirLow', A, ready, hold, end + 1, 8))]
        out[base + 8] = [(50, 100, 0, flag(shot('cast', S, 3, 4, 3, 10), G, 0, 6))]
    skill = lambda frames: [(50, 100, 0, frames)]
    for strong in (0, 1):
        d = 1 + strong
        out[500 + strong] = skill(act('fox', (0, 2 + d, S | K), (1, 2 + d, S | K), (2, 3 + d, S | K), (3, 4, S | K), (4, 5, S | X), (5, 5, S | X), (6, 5, S | X), (7, 4, S | X), (8, 3, S | X)))
        out[505 + strong] = skill(flag(act('bird', (0, 2, S | K), (1, 2, S | K), (2, 2 + d, S | K), (3, 4, S | K), (4, 5, S | X), (5, 5, S | X), (6, 5, S | X), (7, 4, S | X), (8, 3, S | X)), M if strong else 0, 0, 4))
        out[507 + strong] = skill(act('castAir', (0, 2, A | K), (1, 2, A | K), (2, 2 + d, A | K), (3, 5, A | K), (4, 5, A | X), (5, 5, A | X), (6, 5, A | X), (7, 5, A | X)))
        out[515 + strong] = skill(flag(act('seal', (0, 2 + strong, S), (1, 2 + strong, S), (2, 3 + d, S), (3, 3, S | X), (2, 4, S | X), (1, 4, S | X)), M | B, 0, 4))
        out[517 + strong] = skill(flag(act('castAir', (0, 2 + strong, A), (1, 2 + strong, A), (2, 3 + d, A), (3, 3, A | X), (5, 4, A | X), (7, 4, A | X)), M | B, 0, 4))
        out[520 + strong] = skill(act('needle', (0, 2, S | K), (1, 2, S | K), (2, 3 + d, S | K), (3, 4, S | K), (4, 5, S | X), (5, 5, S | X), (6, 4, S | X), (7, 4, S | X), (8, 3, S | X)))
        out[522 + strong] = skill(act('needleAir', (0, 2, A | K), (1, 2, A | K), (2, 3 + d, A | K), (3, 5, A | K), (4, 6, A | X), (5, 6, A | X), (6, 6, A | X)))
        out[530 + strong] = skill(act('blow', (0, 3, S | K), (1, 3, S | K), (2, 5, S | K), (3, 5, S | K), (4, 5, S | K), (5, 5, S | X), (6, 5, S | X), (7, 4, S | X), (8, 4, S | X)))
    out[510] = skill(act('setLamp', (0, 2, S), (1, 2, S), (2, 2, C), (3, 2, C), (4, 3, C), (5, 5, C | X), (6, 4, C | X), (7, 3, S | X)))
    out[511] = skill(act('tossLamp', (0, 3, S), (1, 3, S), (2, 4, S), (3, 4, S), (4, 4, S | X), (5, 4, S | X), (6, 4, S | X), (7, 3, S | X)))
    out[512] = skill(act('castAirLow', (0, 2, A), (1, 2, A), (2, 3, A), (3, 4, A), (4, 4, A | X), (5, 4, A | X), (6, 4, A | X), (7, 4, A | X)))
    out[513] = skill(act('castAir', (0, 3, A), (1, 3, A), (2, 4, A), (3, 4, A), (4, 4, A | X), (5, 4, A | X), (6, 4, A | X), (7, 4, A | X)))
    safe = 0x7000
    for action, wait in ((600, 6), (601, 6), (602, 5), (603, 8)):
        out[action] = [
            (50, 100, 0, act('seal', (0, 3, S | safe), (1, 3, S | safe), (2, 4, S | safe), (3, 6, S | safe), (2, 4, S | safe))),
            (50, 100, 0, act('raise', (0, 3, S | safe), (1, 3, S | safe), (2, 4, S | safe), (3, wait, S | safe), (4, 5, S | safe), (5, 5, S), (4, 5, S), (5, 5, S), (4, 5, S), (5, 5, S | X), (6, 4, S | X), (7, 4, S | X)))]
    out[603] = [out[603][0], (50, 100, 0, act('bow', (0, 5, S | safe), (1, 5, S | safe), (2, 6, S | safe), (3, 8, S | safe), (4, 20, S | safe), (5, 60, S | safe), (6, 6, S | safe), (7, 6, S)))]
    return out


def props():
    """Her objects. Actions and sequences are in TomoriActions.hpp."""
    shot = CLASHES | ROTATES
    box = lambda w, h, x=0, y=0: [(x - w, y - h, x + w, y + h)]
    loop = lambda *frames: (0, 0, 1, list(frames))
    once = lambda *frames: (0, 0, 0, list(frames))
    with_clash = lambda value, seq: (value, *seq[1:])
    glowing = dict(blend=1)
    fly = attack(130, 955, 20, 25, limit=3, stop=8, stop_self=0, gain=10, air=70, vx=500, vy=1000, sound=5, spark=5, flags=SHOT)
    flower = attack(210, 930, 50, 45, limit=5, stop=6, stop_self=0, gain=15, air=71, ground=71, vx=900, vy=1200, sound=7, spark=6, modifier=1, flags=SHOT)
    fox_run = attack(180, 960, 40, 40, limit=3, stop=6, stop_self=0, gain=20, air=71, ground=71, vx=1200, vy=900, sound=6, spark=6, flags=SHOT, chip=20)
    bite = attack(720, 900, 80, 60, limit=10, stop=12, stop_self=6, gain=50, air=71, ground=71, vx=700, vy=1500, sound=8, spark=7, level=2, modifier=1, flags=SHOT, chip=60)
    wings = attack(300, 930, 50, 60, limit=6, stop=8, stop_self=0, gain=25, air=77, ground=77, vx=300, vy=1700, sound=7, spark=6, level=2, modifier=1, flags=SHOT, chip=30)
    burst = attack(850, 880, 150, 60, limit=10, stop=10, stop_self=0, gain=60, air=77, ground=77, vx=900, vy=1900, sound=3, spark=3, level=2, modifier=1, flags=SHOT, chip=80)
    needle = attack(380, 940, 60, 45, limit=5, stop=8, stop_self=0, gain=40, air=71, vx=300, vy=700, sound=6, spark=7, modifier=1, flags=SHOT, chip=30)
    rider = attack(260, 960, 40, 50, limit=3, stop=6, stop_self=0, gain=0, air=71, ground=71, vx=500, vy=1300, sound=7, spark=6, level=2, modifier=1, flags=SPELL, chip=30)
    march = attack(330, 950, 40, 60, limit=3, stop=6, stop_self=0, gain=0, air=71, ground=71, vx=900, vy=1300, sound=7, spark=6, level=2, modifier=1, flags=SPELL, chip=40)
    skull = attack(900, 880, 120, 60, limit=10, stop=12, stop_self=6, gain=0, air=77, ground=77, vx=1500, vy=1700, sound=3, spark=3, level=2, modifier=2, flags=SPELL, chip=120)
    fall = attack(3600, 700, 300, 60, limit=40, stop=10, stop_self=0, gain=0, air=77, ground=77, vx=200, vy=2000, sound=3, spark=3, level=2, modifier=2, flags=SPELL | 0x800000, chip=900)
    flies = lambda color: loop(*[frame(f'fly{k}', 3, shot, fly, box(17, 13), blend=0, color=color, scale=210) for k in (0, 1, 2, 3)])
    dark = 0xFF5A3C78
    flowers = lambda color: loop(*[frame(f'flower{k}', 2, shot, flower, box(40, 40), blend=0, color=color, scale=170) for k in (0, 1, 2)])
    fox = lambda scale: [
        with_clash(30, loop(*[frame(f'fox{k}', 4, CLASHES, fox_run, box(.62 * scale, .36 * scale, .12 * scale, -.5 * scale), blend=0, scale=scale) for k in (0, 1, 2, 1)])),
        with_clash(40, once(frame('fox2', 3, blend=0, scale=scale), frame('fox0', 2, CLASHES, bite, box(.72 * scale, .5 * scale, .1 * scale, -.55 * scale), blend=0, scale=scale),
                            frame('fox3', 7, CLASHES, bite, box(.72 * scale, .5 * scale, .1 * scale, -.55 * scale), blend=0, scale=scale), frame('fox3', 4, blend=0, scale=scale)))]
    birds = lambda scale: with_clash(30, loop(*[frame(f'bird{k}', d, CLASHES, wings, box(.5 * scale, .3 * scale), blend=0, scale=scale) for k, d in ((0, 3), (1, 3), (2, 4), (3, 3))]))
    lit = [frame(f'lamp{k}', 6) for k in (0, 1, 2, 1)]
    flat = lambda image, **more: frame(image, 9999, **more)
    out = {
        800: [with_clash(10, flies(0xFFFFFFFF)), with_clash(10, flies(dark))],
        801: [with_clash(20, flowers(0xFFFFFFFF)), with_clash(20, flowers(dark))],
        802: [loop(*lit), loop(flat('lampOut'))],
        803: [loop(frame('glow', 5, blend=1, color=0xFFB0B0B0, scale=420), frame('glow', 5, blend=1, color=0xFFC8C8C8, scale=430),
                   frame('glow', 5, blend=1, color=0xFFB8B8B8, scale=412))],
        810: [loop(frame('invin000', 9999))],
        811: [loop(frame('invin000', 9999))],
        812: [loop(frame('pin0', 4), frame('pin1', 4))],
        815: fox(130) + fox(190),
        816: [birds(130), birds(190)],
        817: [with_clash(30, loop(frame('needle', 9999, shot, needle, box(60, 9, -10), blend=0, scale=180)))],
        818: [once(*[frame(f'burst{k}', d, blend=0, scale=130) for k, d in ((0, 2), (1, 3), (2, 4))]),
              with_clash(50, once(frame('burst0', 2, CLASHES, burst, box(90, 90), blend=0, scale=220), frame('burst1', 4, CLASHES, burst, box(150, 130), blend=0, scale=250),
                                  frame('burst2', 6, blend=0, scale=270)))],
        819: [loop(flat('black', blend=0, color=0xFFFFFFFF, scale=2200)), loop(flat('black', blend=0, color=0xFFFFFFFF, scale=12000))],
        820: [loop(flat(f'scrap{k}')) for k in range(9)],
        821: [once(*[frame('ring', 3, blend=1, color=c, scale=s) for c, s in ((0xFFFFFFFF, 100), (0xFFD0D0D0, 170), (0xFFA0A0A0, 230), (0xFF606060, 280), (0xFF303030, 320))])],
        822: [loop(flat('spark', blend=1, scale=200))],
        850: [with_clash(50, loop(*[frame(f'horse{k}', 4, CLASHES, rider, box(66, 62), blend=0, scale=140) for k in range(4)]))],
        852: [with_clash(40, loop(frame(f'youkai{k}', 9999, CLASHES, march, box(62, 78, 0, -88), blend=0, scale=165))) for k in range(5)]
        + [with_clash(70, loop(frame('skull', 9999, CLASHES, skull, box(185, 190, 0, -200), blend=0, scale=200)))],
        854: [loop(frame('invin000', 9999))],
        856: [loop(flat('curtainL', blend=0, scale=127)), loop(flat('curtainR', blend=0, scale=127))],
        857: [(0, 0, 0, [frame('blank', 4, 0, fall, [(-3000, -3000, 3000, 3000)])]), loop(flat('blank'))],
        980: [loop(frame('spark', 10, blend=1, scale=150)), loop(frame('glow', 10, blend=1, scale=100))],
        998: [once(frame('screen', 2, blend=0, scale=70), frame('screen', 2, blend=0, scale=105), frame('screen', 9999, blend=0, scale=125)),
              once(frame('screen', 2, blend=0, scale=140), frame('screen', 9999, blend=0, scale=150))],
    }
    return out


def write_pat(actions, aliases, images):
    """images: name -> (texture index, width, height, pivot in pixels)."""
    names = sorted(images, key=lambda name: images[name][0])
    out = [struct.pack('<Bh', 3, len(names)), *[f'{n}.bmp'.encode().ljust(128, b'\0') for n in names], b'']
    count = 0
    for action in sorted(actions):
        for order, (clash, rank, loop, frames) in enumerate(actions[action]):
            count += 1
            out.append(struct.pack('<ihhBi', -2 if order else action, clash, rank, loop, len(frames)))
            for f in frames:
                texture, w, h, (px, py) = images[f['image']]
                custom = f['blend'] is not None
                unit = 1 if custom else 2
                out.append(struct.pack('<i6hHB', texture, 0, 0, w, h, round(px * unit), round(py * unit), f['duration'], 2 if custom else 0))
                if custom:
                    c = f['color']
                    out.append(struct.pack('<h4B4h', f['blend'], c >> 24, c >> 16 & 255, c >> 8 & 255, c & 255, f['scale'], 0, 0, f['turn']))
                out.append(struct.pack('<20hBII', *f['values'], f['modifier'], f['state'], f['attack']))
                for number, boxes in enumerate((f['body'][:1], f['hurt'], f['hit'])):
                    out.append(bytes([len(boxes)]))
                    for b in boxes:
                        out.append(struct.pack('<4i', *b) + (b'\0' if number == 2 else b''))
    for alias, target in aliases.items():
        out.append(struct.pack('<3i', -1, alias, target))
        count += 1
    out[1 + len(names)] = struct.pack('<i', count)
    return b''.join(out)


# --- Text ------------------------------------------------------------------


def encrypted(text):
    data, key, step = bytearray(text.replace('\n', '\r\n').encode('cp932')), 0x8b, 0x71
    for i in range(len(data)):
        data[i] ^= key
        key, step = key + step & 255, step - 107 & 255
    return bytes(data)


CARDS = [
    (100, '手影「狐」', 1, 1, '両手で結んだ狐の影が地を走り　噛み付く。灯りがあれば影法師も同じ狐を放つ', 0),
    (101, '手影「鳥」', 1, 0, '影の鳥が羽ばたいて舞い上がる　対空技。強く結ぶと折り返して　相手を追う', 0),
    (102, '提灯「ともしび」', 1, 3, '提灯を置く、又は投げる。　　　影法師は灯りの反対側に立ち　　灯りに近いほど大きく、強くなる消された提灯もこれで灯し直す', 0),
    (103, '換影「影法師」', 1, 4, '自分と影の位置を入れ替える。　強く行うと、元の場所の影が　　破裂する', 0),
    (200, '灯符「走馬灯」', 2, 2, '影絵の騎馬が身の周りを巡り　　触れた相手を撥ね飛ばす', 0),
    (201, '影符「百鬼夜行絵巻」', 2, 3, '妖怪達の影が列を成して舞台を　横切る。しんがりは大髑髏', 0),
    (202, '影戯「昨日の私」', 2, 3, '直前の五秒間の自分が影となって同じ動きをもう一度演じる', 1),
    (203, '終幕「落幕」', 2, 5, '幕が下りる。舞台の上に逃げ場は無い', 2),
]
DECK = [200, 200, 200, 201, 201, 201, 202, 202, 202, 203, 203, 100, 100, 101, 101, 102, 103, 103, 0, 1]
WIN = [
    ('普', '影は消えないよ。\n灯りがある限り、ね。'),
    ('嬉', '良い舞台だったね。\n幕の裏側からの眺めも悪くないよ。'),
    ('余', '足元に気をつけて。\nあなたの影、もう縫っちゃったから。'),
]


def spellcard_csv(modern):
    rows = ['#"番号","名前","タイプ","消費","説明","出現","レアリティ"']
    for number, name, kind, cost, text, tier in CARDS:
        more = f',0,0,0,0,0,0,{NUMBER},{number}' if modern else ''  # cards it leads to, owner, order
        rows.append(f'{number},"{name}",{kind},{cost},"{text}",0,{tier}{more}')
    return '\n'.join(rows) + '\n'


def main():
    source, target = Path(sys.argv[1]), Path(sys.argv[2])
    archives = Archives(source)
    modern = Archives(Path(sys.argv[3]), 'th123') if len(sys.argv) > 3 else None
    files = {}
    keys = [(name, index) for name, (count, *_) in GROUPS.items() for index in range(count)]
    with Pool(10) as pool:
        large = [pool.apply_async(pictures, (part,)) for part in range(PARTS + bool(modern))]
        drawn = pool.map(draw_sprite, keys, chunksize=6)
        large = {name: picture for part in large for name, picture in part.get().items()}
    indexed, palette = quantize([d[0] for d in drawn])
    images, points, home = {}, {}, f'data/character/{NAME}/'
    for (name, index), pixels, (_, pivot, spots) in zip(keys, indexed, drawn):
        sheet, full = padded(pixels), f'{name}{index:03}'
        images[full] = len(images), sheet.shape[1], sheet.shape[0], pivot
        points[full] = spots
        files[f'{home}{full}.cv2'] = cv2_indexed(sheet)
    for name, (image, pivot) in effects().items():
        sheet = padded(np.asarray(image))
        images[name] = len(images), sheet.shape[1], sheet.shape[0], pivot
        files[f'{home}{name}.cv2'] = cv2_color(Image.fromarray(sheet))
    actions, aliases = common_actions(archives, modern)
    for sequence in actions[696]:
        for f in sequence[3]:
            if f['hit']:
                f['hit'] = [around(points['finish003'], 'arc', 'foot', 'knee', pad=16)]
    actions.update(melee(points))
    if modern:
        aliases[330] = 300
    actions.update(casting())
    actions.update(props())
    files[f'{home}{NAME}.pat'] = write_pat(actions, aliases, images)
    files[f'{home}palette000.pal'] = palette_file(palette)
    files[f'{home}palette001.pal'] = palette_file(moonlit(palette))
    files[f'{home}palette002.pal'] = palette_file(moonlit(palette[:, [0, 2, 1]]))

    if modern:  # eight colours to choose from
        for number, order in enumerate(((1, 2, 0), (1, 0, 2), (2, 0, 1), (0, 2, 1), (2, 1, 0)), 3):
            files[f'{home}palette{number:03}.pal'] = palette_file(palette[:, order])
    for name, (image, bits) in large.items():
        files[name] = cv2_color(image, bits)

    # The small figure of the select screen is the standing sprite at half size.
    select = f'data/scene/select/character/{NAME}/'
    pat = bytearray((modern or archives).read('data/scene/select/character/sakuya/stand.pat'))
    pat = pat.replace(b'sakuya', NAME.encode())  # th123 adds ten pictures of the chosen fighter
    files[f'{select}stand.pat'] = bytes(pat)
    files[f'{select}palette000.pal'] = files[f'{home}palette000.pal']
    icons = [(f'{index:03}', ('stand', index)) for index in range(6)]
    if modern:
        icons += [(f'b{index:03}', ('win', min(index, 10 - index))) for index in range(10)]
    for number, key in icons:
        at = keys.index(key)
        files[f'{select}{NAME}{number}.cv2'] = cv2_indexed(stand_icon(modern or archives, indexed[at], drawn[at][1]))

    table = f'data/csv/{NAME}/'
    files[f'{table}spellcard.cv1'] = encrypted(spellcard_csv(modern))
    files[f'{table}deck.cv1'] = encrypted(','.join(f'{n:03}' for n in DECK) + '\n')
    files[f'data/scenario/{NAME}/win.cv0'] = encrypted(''.join(
        f'Label:common{k}\nFace:win,{face}\n{text}\\\nEnd:\n' for k, (face, text) in enumerate(WIN)))
    for number, content in sounds.files().items():
        files[f'data/se/{NAME}/{number:03}.cv3'] = content
    for name, content in files.items():
        path = target / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
    print(f'{len(files)} files in {target}')


def stand_icon(archives, pixels, pivot):
    data = archives.read(f'data/scene/select/character/sakuya/sakuya000.cv2')
    _, w, h, stride, _ = struct.unpack_from('<BIIII', data)
    out = np.zeros((h, stride), np.uint8)
    top, left = h - 4 - pivot[1], 30 - pivot[0]
    for y in range(pixels.shape[0]):
        for x in range(pixels.shape[1]):
            if pixels[y, x] and 0 <= y + top < h and 0 <= x + left < w:
                out[y + top, x + left] = pixels[y, x]
    return out


if __name__ == '__main__':
    main()
