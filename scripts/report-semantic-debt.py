#!/usr/bin/env python3
"""Report source locations that still encode layout or addresses instead of meaning.

A read-only work selector after TH08's scanner and TH20's port of it, not a
completion metric: a
match can be a legitimate wire format, an intentional unknown, or a name the
target does not yet support. Review the evidence before changing source.

Categories:
  anonymous-member   offset-named members and locals (field_24, value_3a8, ...)
  address-name       identifiers carrying an original address (draw_44b020)
  view-overlay       *View overlay types that reinterpret another object
  raw-offset         byte-pointer arithmetic with a constant offset
  absolute-address   casts of a numeric address to a pointer
  placeholder-bits   bit-fields named as filler (lower, upper, middle, reserved,
                     remaining_bits, a_and_b_bits); unnamed padding is `: N`
  offset-type        type names that carry a byte offset (AnimationFlagByte0B)
  protocol-literal   bare numbers for a named protocol domain (src/*Protocol.hpp):
                     sound-effect and scene ids, opcode and display-mode tests
  numbered-member    generic storage nouns distinguished only by an index
  domain-literal     a number where a named domain exists: button, skill-level and
                     spawn-parameter indices, fighter action comparisons,
                     set_action arguments, stage and tune numbers and shared
                     effect ids
  link-binding       /ALTERNATENAME bindings the game link still needs (LINK_ALIASES)

It does not judge whether a name is meaningful. Beyond the domain-literal forms
it does not find numbers passed where an enum already exists; review those by
domain.

usage: scripts/repo-python scripts/report-semantic-debt.py [--category C] [--path P]
       [--top N] [--details] [--json] [--fail]

--fail exits with status 1 when any selected category has a finding.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CATEGORIES = ("anonymous-member", "offset-suffix", "address-name", "view-overlay", "native-name",
              "raw-offset", "absolute-address", "placeholder-bits", "offset-type", "protocol-literal",
              "link-binding", "numbered-member", "domain-literal")
WORDS = ("field|unk|unknown|value|object|point|vector|timer|word|byte|dword|flag|flags|pointer|local|"
         "scalar|handle|resource|counter|bits|state|data|float|int|matrix|callback|node|list|array")
PATTERNS = {
    "anonymous-member": re.compile(rf"\b(?:{WORDS})_[0-9a-f]{{2,7}}\b"
                                   r"|\b(?:unread|unused|unwritten|reserved)_[0-9a-f]{2,4}\b"),
    # Generic storage nouns told apart only by an index (`surface_sprite_0`,
    # `slot3`, `worker_1`): name each by its role once the users show it.
    "numbered-member": re.compile(r"\b(?:\w+_)?(?:slot|animation|sprite|worker|thread|param|field|value|word|entry"
                                  r"|handle|object|data|item|array|buffer|pointer|unknown|unk)_?\d\b"),
    "address-name": re.compile(r"\b[A-Za-z][A-Za-z0-9]*(?:_[A-Za-z0-9]+)*_(?:00)?[4-6][0-9a-f]{5}\b"),
    # Any other identifier whose last component is a hex offset or size
    # (`operand_10`, `timer_12400`, `draw_mesh_2425`); the suffix has a digit.
    "offset-suffix": re.compile(r"\b(?!(?:%s)_[0-9a-f]{2,7}\b)[A-Za-z][A-Za-z0-9]*(?:_[A-Za-z0-9]+)*?_(?:0x)?"
                                r"(?=[0-9a-f]*[0-9])[0-9a-f]{2,7}(?:_to_[0-9a-f]+)?\b(?<!_00[4-6][0-9a-f]{5})" % WORDS),
    "view-overlay": re.compile(r"\b[A-Z][A-Za-z0-9]*View\b"),
    "native-name": re.compile(r"\b(?:Native[A-Z][A-Za-z0-9]*|native_[A-Za-z0-9_]+)\b(?<!View)"),
    "raw-offset": re.compile(r"reinterpret_cast\s*<\s*(?:const\s+)?(?:(?:std::)?u?int8_t|unsigned\s+char|char|std::byte|BYTE)"
                             r"\s*\*\s*>[^;]*?\+\s*0x[0-9a-f]+"
                             # a byte view of a member plus a decimal offset, or a fixed-size record view
                             r"|reinterpret_cast\s*<\s*(?:const\s+)?(?:std::)?u?int8_t\s*\*\s*>\s*\(\s*&[^;]*?\)\s*\+\s*\d+"
                             # an offset-taking accessor macro
                             r"|#[ \t]*define[ \t]+\w+\([^)]*\)[^\n]*reinterpret_cast\s*<[^>]*char\s*\*\s*>[^\n]*\+"
                             r"|reinterpret_cast\s*<[^>;]*\(\s*\*\s*\)\s*\["
                             # a byte view of an object indexed by a constant offset
                             r"|reinterpret_cast\s*<[^>;]*char\s*\*\s*>\s*\([^;()]*\)\s*\[\s*0x[0-9a-f]+\s*\]",
                             re.IGNORECASE),
    "placeholder-bits": re.compile(r"\b(?:lower|upper|low|middle|high|rest|remaining\w*|reserved\w*|other|spare|padding"
                                   r"|\w+_and_\w+_bits|bits_(?:below|above)\w*)\s*:\s*\d+\s*[,;]"),
    "offset-type": re.compile(r"\b[A-Z]\w*(?:Byte|Word|Dword)[0-9A-F]{2}\w*\b"),
    "protocol-literal": re.compile(r"\b(?:request_effect|request_effect_at|cancel_effect|set_effect_pan_at|request_scene)"
                                   r"\(\s*-?(?:0x[0-9a-f]+|\d+)\b"
                                   r"|\b(?:opcode|next_scene_value\(\)|display_mode\(\)|saved_display_mode|next_scene|current_scene)"
                                   r"\s*(?:==|!=|<=|>=)\s*-?(?:0x[0-9a-f]+|\d+)\b", re.IGNORECASE),
    "domain-literal": re.compile(r"(?:(?<=[.>])buttons|\bskill_levels|\bspawn_params)\s*\[\s*\d+\s*\]"
                                 # the arrays passed as spawn words (sizes in declarations are 3 or more)
                                 r"|(?<!float )\b\w*params(?:_\w+)?\)?\s*\[\s*[0-2]\s*\]"
                                 r"|\b(?:current_action|previous_action)\s*(?:==|!=|<=|>=|<|>)\s*[1-9]\d*\b"
                                 r"|\bset_action\s*\(\s*[1-9]\d*\b"
                                 # stages and battle tunes (StageIds.hpp)
                                 r"|\b(?:g_battle_stage|(?<=[.>])stage|(?<=[.>])bgm_id)\s*[!=<>]?=\s*\d+\b"
                                 r"|\bchange_stage\s*\(\s*\d+\b"
                                 # effect ids, also through the macros and forwarders
                                 r"|\b(?:emit_effect|EFFECT|EMIT|emit_fighter_effect\w*)\s*\([\s\\]*\d+\b"
                                 r"|\bBURST\s*\(\s*\d+\s*,\s*\d+\b"),
    "absolute-address": re.compile(r"reinterpret_cast\s*<[^>\n]+\*>\s*\(\s*0x[0-9a-f]+", re.IGNORECASE),
}
# Decimal indices of a recorded protocol (renderer group 10, draw mode 9)
# are names, not offsets.
PROTOCOL_INDEX = re.compile(r"_(?:group|mode|layer|stage|opcode|command)_?\d+$|_[23]d$")
# Overlays the exact build needs. Each has a comment at its declaration and is
# listed separately rather than counted.
JUSTIFIED = {
    "AyaObjectSpawnWordCallView": "action 811 keeps its own call signature; the shared one reverses two loads",
    "ReimuObjectOwnerSpawnView": "the typed call reschedules action 869's x87 heading update",
    "PatGroupDequeReadView": "reads the deque fields that the inlined checked iterator read",
}
# Link bindings the original executable needs: identical-code folding merged
# these bodies, or the source declares a listed overlay or result signature.
# Any other binding is counted.
JUSTIFIED_BINDINGS = (
    "?update_fight@CBattleManagerStory@", "?update_end_menu@CBattleManagerStory@",
    "?on_resume@CMenuResult@", "?on_scene_exit@Ending@",
    "?load_texture@TitleResourceManager@", "?emit_effect@EffectObjectBase@",
    "?spawn_owned_object_via_manager@ReimuObjectOwnerSpawnView@",
    "?spawn_unparented_related_object@AyaObjectSpawnWordCallView@",
    "?initialize_battle_state@Aya@",
    *("?update_cpu_action_policy@%s@" % fighter for fighter in
      ("Sakuya", "Patchouli", "Youmu", "Remilia", "Yuyuko", "Yukari", "Suika",
       "Udonge", "Iku", "Tenshi")),
)
# Names taken from the Windows SDK or standard library, and the 16.16 fixed-point format.
SDK_NAMES = re.compile(r"data[1-4]|\w*_buffer8|native_handle|Fixed16_16")
# The name of a compile-time layout assertion describes the offset it checks.
ASSERT_NAME = re.compile(r"(typedef\s+char\s+)(\w+)(?=\s*\[)")
COMMENT = re.compile(r"//.*?$|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"", re.DOTALL | re.MULTILINE)


def strip_comments(text: str) -> str:
    """Blank comments and string literals, keeping line numbers."""
    return COMMENT.sub(lambda m: "\n" * m.group(0).count("\n"), text)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--category", choices=CATEGORIES, action="append")
    parser.add_argument("--path", default="src")
    parser.add_argument("--top", type=int, default=15)
    parser.add_argument("--details", action="store_true")
    parser.add_argument("--json", action="store_true")
    parser.add_argument("--fail", action="store_true")
    args = parser.parse_args()
    selected = args.category or list(CATEGORIES)
    base = (ROOT / args.path).resolve()
    files = [base] if base.is_file() else sorted(p for p in base.rglob("*") if p.suffix in (".cpp", ".hpp", ".h", ".inl", ".inc"))
    findings: list[dict] = []
    justified: Counter = Counter()
    justified_bindings = 0
    for path in files:
        text = ASSERT_NAME.sub(r"\1assertion", strip_comments(path.read_text(errors="replace")))
        for category in selected:
            pattern = PATTERNS.get(category)
            if pattern is None:
                continue
            for match in pattern.finditer(text):
                if category == "offset-suffix" and (PROTOCOL_INDEX.search(match.group(0))
                                                    or match.group(0).isupper()):  # SDK constants (VK_OEM_102)
                    continue
                if SDK_NAMES.fullmatch(match.group(0)):
                    continue
                if match.group(0) in JUSTIFIED:
                    justified[match.group(0)] += 1
                    continue
                findings.append({"category": category, "path": str(path.relative_to(ROOT)),
                                 "line": text.count("\n", 0, match.start()) + 1, "match": match.group(0)[:80]})
    if "link-binding" in selected:
        import importlib.util
        spec = importlib.util.spec_from_file_location("probe_game_link", ROOT / "scripts/probe-game-link.py")
        module = importlib.util.module_from_spec(spec)
        sys.path.insert(0, str(ROOT / "scripts"))
        spec.loader.exec_module(module)
        for view, owner in module.LINK_ALIASES:
            if view.startswith(JUSTIFIED_BINDINGS):
                justified_bindings += 1
                continue
            findings.append({"category": "link-binding", "path": "scripts/probe-game-link.py", "line": 0,
                             "match": f"{view} -> {owner}"[:160]})
    totals = Counter(f["category"] for f in findings)
    distinct = {c: len({f["match"] for f in findings if f["category"] == c}) for c in selected}
    per_file = Counter(f["path"] for f in findings if f["category"] != "link-binding")
    if args.json:
        print(json.dumps({"totals": totals, "distinct": distinct, "findings": findings,
                          "justified": justified}, indent=1))
        return 0
    print(f"{len(files)} source files")
    for category in selected:
        print(f"{category:18} {totals.get(category, 0):6} occurrences  {distinct.get(category, 0):5} distinct")
    if justified_bindings:
        print(f"justified          {justified_bindings:6} link bindings (see JUSTIFIED_BINDINGS)")
    for name, count in sorted(justified.items()):
        print(f"justified          {count:6} {name}: {JUSTIFIED[name]}")
    print(f"\ntop {args.top} files")
    for path, count in per_file.most_common(args.top):
        print(f"{count:6}  {path}")
    if args.details:
        for f in findings:
            print(f"{f['category']}\t{f['path']}:{f['line']}\t{f['match']}")
    return 1 if args.fail and findings else 0


if __name__ == "__main__":
    sys.exit(main())
