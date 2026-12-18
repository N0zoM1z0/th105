"""Pass a spawn's word array as `const unsigned *`.

Views declared the sixth argument of `spawn_owned_object_via_manager` and of
the object spawn helpers as an int, `const void *` or a float array; the
real methods take the manager's `const unsigned *`.
"""
import re


def fix_spawn_args(text: str) -> str:
    out, pos = [], 0
    for m in re.finditer(r'\b(?:spawn_owned_object_via_manager|spawn_(?:un)?parented_related_object)\s*\(', text):
        if m.start() < pos:
            continue
        depth, i, args, start = 1, m.end(), [], m.end()
        while depth:
            ch = text[i]
            if ch in '([{':
                depth += 1
            elif ch in ')]}':
                depth -= 1
            elif ch == ',' and depth == 1:
                args.append(text[start:i]); start = i + 1
            i += 1
        args.append(text[start:i - 1])
        if len(args) == 7:
            arg = args[5].strip()
            arg = re.sub(r'^reinterpret_cast<(?:int|const void \*|void \*|const float \*|float \*)>\((.*)\)$', r'\1', arg, flags=re.S)
            if arg not in ('0', 'NULL') and not arg.startswith('reinterpret_cast<const unsigned *>'):
                lead = args[5][:len(args[5]) - len(args[5].lstrip())]
                args[5] = f'{lead}reinterpret_cast<const unsigned *>({arg})'
        out.append(text[pos:m.end()] + ','.join(args) + ')')
        pos = i
    out.append(text[pos:])
    return ''.join(out)


if __name__ == '__main__':
    import sys
    from pathlib import Path
    for name in sys.argv[1:]:
        path = Path(name)
        text = path.read_text()
        new = fix_spawn_args(text)
        if new != text:
            path.write_text(new)
            print(name)
