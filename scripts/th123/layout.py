"""The source tree with the object layouts of th123 (1.10a).

th123 was built from a later state of the same source. Its fighters and objects
have the fields of TH10.5 in the same order with new ones in between, so a few
inserted members give the th123 layout. copy_sources() writes the tree and
moves the offsets in the headers' compile-time checks along, which keeps them
working. The gaps come from comparing the displacements of matched functions.
"""
from pathlib import Path
import re
import shutil

# (first TH10.5 offset, distance to the same field in th123)
SHIFTS = [
    (0x000, 0x00), (0x174, 0x10), (0x188, 0x18), (0x194, 0x1C), (0x4A8, 0x74), (0x4C8, 0x7C),
    (0x4D8, 0x7C), (0x4DC, 0x88), (0x4E4, 0x89), (0x4E8, 0x8B), (0x4F0, 0x8C), (0x570, 0xA0),
    (0x750, 0xA4), (0x754, 0xAC), (0x759, 0xB4), (0x778, 0xDC), (0x78C, 0xE0), (0x7A0, 0xEC),
]


def moved(offset):
    return offset + [shift for start, shift in SHIFTS if start <= offset][-1]


def pad(name, size):
    return f'    unsigned char th123_{name}[{size}];\n'


# file: [(text that occurs once, text put in front of it)]
MEMBERS = {
    'battle/animation/AttackObject.hpp': [
        ('    short health;\n    short max_health;', pad('before_health', 0x10)),
        ('    // A reflection increments this', pad('before_reflection', 8)),
        ('    th105::AttackBounds *bounds;', pad('before_bounds', 4)),
    ],
    'battle/animation/PatResourceContracts.hpp': [
        ('};\n\nstruct PatGroup {', pad('frame_tail', 0x20)),
    ],
    'characters/Character.hpp': [
        ('    short melee_invulnerable_time;', pad('before_invulnerability', 0x58)),
        ('    float drizzle_damage_multiplier;', pad('before_drizzle', 8)),
        ('    // Frame-local multipliers for displacement', pad('before_movement_scale', 0xC)),
        ('    unsigned char wrong_stance_guard_crush;', pad('before_guard_crush', 1)),
        ('    signed char round_marks;', '    unsigned char th123_movement_flags[2];\n'),
        ('    CSprite unused_sprite;', pad('before_unused_sprite', 0x14)),
    ],
    'characters/CharacterEx.hpp': [
        ('    // Set on move entry and cleared when the button is released; picks', pad('before_button', 4)),
        ('    // Blue Sky clears these outside', pad('before_cancel', 8)),
        ('    unsigned char seal_aura_active;', pad('before_seal', 8)),
        ('    float motion_x;\n', pad('before_motion', 0x28)),
        ('    // Battle reset clears both cues', pad('before_cues', 4)),
        ('    short default_center_x;', pad('before_center', 0xC)),
    ],
}
# The objects' links to their fighter, parent and children follow the work slots.
LINKS = '''    FighterType *owner_character;
    ObjectType *parent_object;              // Borrowed; cleared by the parent.
    std::deque<ObjectType *> child_objects; // Borrowed entries; pool owns the objects.
'''
CHECK = re.compile(r'(offsetof\((\w+),\s*[\w.]+\)\s*==\s*)(0x[0-9a-fA-F]+)')
# Structures whose offsets count from a fighter or object.
WHOLE = {'AnimationObject', 'AttackObject', 'Character', 'CharacterEx', 'CharacterObject',
         'Sakuya', 'Patchouli', 'Tomori', 'Komachi'}


def convert(name, text):
    for anchor, insert in MEMBERS.get(name, []):
        if text.count(anchor) != 1:
            raise SystemExit(f'{name}: {anchor.strip()!r} occurs {text.count(anchor)} times')
        text = text.replace(anchor, insert + anchor)
    if name == 'characters/RosterObjectBase.hpp':
        counters = '    short graze_count;\n    short clash_count;\n'
        if text.count(LINKS) != 1 or text.count(counters) != 1:
            raise SystemExit(f'{name}: changed')
        text = text.replace(LINKS, pad('before_work', 8))
        text = text.replace(counters, pad('before_counters', 8) + counters + LINKS.replace(
            'std::deque<ObjectType *> child_objects;', 'unsigned char child_list[12];'))
    if name == 'characters/tomori/TomoriActions.hpp':
        text = text.replace('CharacterTomori = 15', 'CharacterTomori = 22')
    if name == 'characters/InputPolicyMacros.hpp':  # START_SKILL
        text = re.sub(r'\(?cancel_blocked\)? = 1;', 'start_string_skill(*this, cancel_blocked);', text)
        text += ('namespace th105 {\nclass CharacterEx;\n}\n'
                 'void start_string_skill(th105::CharacterEx &fighter, unsigned char &cancel_blocked);\n')
    if name == 'characters/RosterObjectPools.hpp':
        text = re.sub(r'typedef char\s[^;]*;', '', text)
    if re.match(r'characters/(?!sakuya|patchouli|tomori)\w+/', name):  # only th123's own code uses them
        text = re.sub(r'typedef char\s[^;]*;', '', text)
    text = re.sub(r'(TH105_CHARACTER_OFFSET\(\w+, )(0x[0-9a-fA-F]+)',
                  lambda m: f'{m[1]}{moved(int(m[2], 16)):#x}', text)

    def check(match):
        offset = int(match[3], 16)
        if match[2] in WHOLE:
            return f'{match[1]}{moved(offset):#x}'
        if match[2] == 'AttackObjectState':
            return f'{match[1]}{moved(offset + 0x158) - 0x158:#x}'
        return match[0]

    return CHECK.sub(check, text)


def copy_sources(source, target, sizes):
    """sizes: class -> sizeof in th123, for the checks of whole sizes."""
    shutil.rmtree(target, ignore_errors=True)
    for path in Path(source).rglob('*'):
        if path.suffix not in ('.cpp', '.hpp', '.h', '.inc'):
            continue
        name = path.relative_to(source).as_posix()
        text = convert(name, path.read_text())
        if path.suffix == '.hpp':
            text = re.sub(r'(sizeof\((\w+)\)\s*==\s*)(0x[0-9a-fA-F]+)',
                          lambda m: f'{m[1]}{sizes[m[2]]:#x}' if m[2] in sizes else m[0], text)
        (target / name).parent.mkdir(parents=True, exist_ok=True)
        (target / name).write_text(text)
