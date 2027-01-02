"""Move data for th123: TH10.5 .pat files in its format, and the changes of build-plus.py."""
from dataclasses import replace
import struct

SAKUYA = 'data/character/sakuya/sakuya.pat'
PATCHOULI = 'data/character/patchouli/patchouli.pat'
# Owner actions that run this repository's code, which expects TH10.5's frames.
TRANSPLANTED = {SAKUYA: (505, 506), PATCHOULI: ()}


def header(data):
    count, = struct.unpack_from('<h', data, 1)
    return [data[3 + 128 * i:131 + 128 * i].split(b'\0')[0].split(b'.')[0].lower() for i in range(count)]


def convert_frame(frame, texture=None):
    """A version 3 frame as version 5: two scales instead of one, 30 more bytes."""
    if texture is not None:
        frame = struct.pack('<i', texture) + frame[4:]
    if frame[18] == 2:
        frame = frame[:27] + frame[25:]
    return frame + bytes(30)


def convert(data, sequences):
    """A whole version 3 file as version 5."""
    start = 7 + 128 * len(header(data))
    out, done = [b'\5' + data[1:start]], start
    for _, _, head, frames in sequences(data):
        out.append(data[done:head + 9])  # also the aliases before it
        out += [convert_frame(data[first:last]) for *_, (first, last) in frames]
        done = frames[-1][4][1] if frames else head + 9
    return b''.join(out) + data[done:]


def transplant(target, source, actions, sequences):
    """Replace whole actions of a version 5 file by those of a version 3 file."""
    textures = {name: index for index, name in enumerate(header(target))}
    names = header(source)
    taken = {action: [] for action in actions}
    for action, index, head, frames in sequences(source):
        if action in taken:
            taken[action].append(struct.pack('<i', -2 if index else action) + source[head:head + 9])
            for *_, (first, last) in frames:
                texture, = struct.unpack_from('<i', source, first)
                taken[action].append(convert_frame(source[first:last], textures[names[texture]]))
    out, done = [], 0
    for action, index, head, frames in sequences(target):
        if action in taken:
            out.append(target[done:head - 4])
            if index == 0:
                out += taken[action]
            done = frames[-1][4][1]
    return b''.join(out) + target[done:]


def plans(plus):
    """The plans of build-plus.py, with th123's own new skills strengthened alike."""
    sakuya, patchouli = plus.SAKUYA, plus.PATCHOULI
    faster = {action: change for action, change in patchouli.faster.items() if action not in (528, 586)}
    faster.update(dict.fromkeys((507, 508, 510, 511, 532, 533, 547, 548, 550, 551, 570, 571, 591),
                                (0.6, plus.ARMORED)))
    return {
        SAKUYA: replace(sakuya, clash={30: sakuya.clash[30] + (820, 821, 822, 823),
                                       40: sakuya.clash[40] + (860, 861, 862)}),
        PATCHOULI: replace(
            patchouli, faster=faster,
            clash={30: patchouli.clash[30] + (812, 817, 822),
                   40: patchouli.clash[40] + (861, 862, 863)},
            frames={(603, 0): ((2, 2, 2, 2, 2, 6), plus.ARMORED)}),  # Royal Flare
    }


def strengthened(name, target, source, plus):
    moved = transplant(target, source, TRANSPLANTED[name], plus.sequences)
    return plus.strengthen(moved, plans(plus)[name])


def own_character(files, sequences):
    """Tomori's made files, name -> content, for th123."""
    return {name: convert(content, sequences) if name.endswith('.pat') and content[0] == 3 else content
            for name, content in files.items()}
