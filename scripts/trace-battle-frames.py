#!/usr/bin/env python3
"""Run a staged TH105 executable and log a per-frame battle state trace.

The stage directory holds th105.exe and the game files (see
scripts/run-game.py). Drive the game yourself, for example to play a replay;
whenever the battle frame counter advances, the tracer records both
fighters' state and the RNG word. A snapshot is kept only when three reads
1 ms apart agree and the presentation tick has completed the local frame.
This excludes snapshots from a stalled update even if their values stay still.
Compare traces with scripts/compare-battle-frames.py.

Addresses come from the native link map (--map) or are the pinned 1.06a
ones (--original). The tracer must be an ancestor of the game process to read
its memory, which this script is.
"""
import argparse
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import time

from shared_runtime import ROOT, command

ORIGINAL = {'scene': 0x007028D0, 'renderer': 0x006FBCA4, 'battle_tick': 0x006FBC98,
            'mt_index': 0x006FA1FC, 'mt_state': 0x006FDEF0}
MAP_SYMBOLS = {
    'scene': ('?g_application_state@th105@@3UApplicationState@1@A', 0xB0),
    'renderer': ('?g_scene_renderer@th105@@3PAUCBattleManagerBase@1@A', 0),
    'battle_tick': ('?g_battle_frames@th105@@3HA', 0),
    'mt_index': ('?g_mt19937_index@th105@@3HA', 0),
    'mt_state': ('?g_mt19937_state@th105@@3PAIA', 0),
}
# Fighter fields: name, offset, struct format. Floats compare as raw bits.
FIELDS = [('x', 0xEC, 'I'), ('y', 0xF0, 'I'), ('vx', 0xF4, 'I'), ('vy', 0xF8, 'I'), ('ax', 0xFC, 'I'),
          ('ay', 0x100, 'I'), ('facing', 0x104, 'B'), ('action', 0x13C, 'h'), ('sequence', 0x13E, 'h'),
          ('frame', 0x140, 'h'), ('timer', 0x142, 'h'), ('hp', 0x174, 'h'), ('round_damage', 0x178, 'i'),
          ('result', 0x180, 'I'), ('c482', 0x482, 'h'), ('c484', 0x484, 'h'), ('c486', 0x486, 'h'),
          ('c488', 0x488, 'h'), ('g48c', 0x48C, 'h'), ('state4b8', 0x4B8, 'i'), ('xs', 0x4DC, 'I'),
          ('ys', 0x4E0, 'I'), ('c558', 0x558, 'h'), ('s55a', 0x55A, 'b'), ('f6b4', 0x6B4, 'i')]
BATTLE_SCENE = 5


def addresses_from_map(path: Path) -> dict:
    text = path.read_text(errors='replace')
    out = {}
    for key, (symbol, offset) in MAP_SYMBOLS.items():
        m = re.search(r'^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+' + re.escape(symbol) + r'\s+([0-9a-f]{8})', text, re.M)
        if not m:
            raise SystemExit(f'{symbol} is not in {path}')
        out[key] = int(m.group(1), 16) + offset
    return out


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('stage', type=Path, help='directory with th105.exe and the game files')
    source = parser.add_mutually_exclusive_group(required=True)
    source.add_argument('--map', type=Path, help='link map of the staged native executable')
    source.add_argument('--original', action='store_true', help='the staged executable is the pinned 1.06a original')
    parser.add_argument('--out', type=Path, required=True, help='trace file to write')
    parser.add_argument('--prefix', type=Path, default=ROOT / '.analysis/game-link-smoke-wine')
    parser.add_argument('--status', type=Path, help='file that receives the current scene id on each change')
    args = parser.parse_args()
    at = ORIGINAL if args.original else addresses_from_map(args.map)
    stage = args.stage.resolve()
    if not (stage / 'th105.exe').is_file():
        parser.error(f'{stage}/th105.exe is missing')
    env = dict(os.environ, LIBGL_ALWAYS_SOFTWARE=os.environ.get('LIBGL_ALWAYS_SOFTWARE', '1'))
    with (stage / 'wine.log').open('wb') as wine_log:
        process = subprocess.Popen(command('wine', stage / 'th105.exe', prefix=args.prefix), cwd=stage,
                                   env=env, stdout=wine_log, stderr=subprocess.STDOUT)
        trace(process, at, args.out, args.status)
    return process.returncode or 0


def game_pid(process) -> int | None:
    """The th105.exe process below the shared-runtime wrapper."""
    pending = [process.pid]
    while pending:
        pid = pending.pop()
        try:
            if Path(f'/proc/{pid}/comm').read_text().strip() == 'th105.exe':
                return pid
            for task in Path(f'/proc/{pid}/task').iterdir():
                children = (task / 'children').read_text().split()
                pending.extend(int(c) for c in children)
        except OSError:
            continue
    return None


def trace(process, at: dict, out: Path, status: Path | None) -> None:
    def u32(mem, address):
        mem.seek(address)
        return struct.unpack('<I', mem.read(4))[0]

    def snapshot(mem):
        completed_tick = u32(mem, at['battle_tick'])
        manager = u32(mem, at['renderer'])
        if not manager:
            return None
        mem.seek(manager)
        head = mem.read(0x8C)
        counter = struct.unpack_from('<I', head, 4)[0]
        phase = struct.unpack_from('<I', head, 0x88)[0]
        fighters = struct.unpack_from('<II', head, 0xC)
        if not all(fighters):
            return None
        values = []
        for fighter in fighters:
            mem.seek(fighter)
            raw = mem.read(0x6B8)
            values += [struct.unpack_from('<' + kind, raw, offset)[0] for _, offset, kind in FIELDS]
        index = u32(mem, at['mt_index'])
        values += [index, u32(mem, at['mt_state'] + 4 * (index % 624))]
        if u32(mem, at['battle_tick']) != completed_tick:
            return None
        return (manager, phase, counter, completed_tick), tuple(values)

    fields = [f'{side}.{name}' for side in ('p1', 'p2') for name, _, _ in FIELDS] + ['mt_index', 'mt_word']
    frames = 0
    last_scene = last_stamp = previous_stamp = phase_tick = pid = None
    with out.open('w', buffering=1) as log:
        log.write('# frame ' + ' '.join(fields) + '\n')
        while process.poll() is None:
            pid = pid or game_pid(process)
            if pid is None:
                time.sleep(0.2)
                continue
            try:
                with open(f'/proc/{pid}/mem', 'rb', 0) as mem:
                    scene = struct.unpack('<i', (mem.seek(at['scene']), mem.read(4))[1])[0]
                    if scene != last_scene:
                        last_scene = scene
                        if status:
                            status.write_text(str(scene))
                    if scene != BATTLE_SCENE:
                        last_stamp = previous_stamp = phase_tick = None
                        time.sleep(0.05)
                        continue
                    first = snapshot(mem)
                    if not first:
                        time.sleep(0.002)
                        continue
                    stamp, values = first
                    _, _, counter, tick = stamp
                    # The dispatcher increments the local counter before simulation;
                    # presentation increments the global tick after it. Phase entry
                    # resets only the local counter, so learn the offset per phase.
                    same_phase = (previous_stamp is not None and stamp[:2] == previous_stamp[:2]
                                  and counter >= previous_stamp[2] and tick >= previous_stamp[3])
                    if not same_phase:
                        phase_tick = None
                    if counter == 0 or (same_phase and counter == previous_stamp[2]
                                        and tick == previous_stamp[3] + 1):
                        phase_tick = tick - counter
                    previous_stamp = stamp
                    if phase_tick is None or tick - counter != phase_tick or stamp == last_stamp:
                        time.sleep(0.002)
                        continue
                    time.sleep(0.001)
                    second = snapshot(mem)
                    time.sleep(0.001)
                    if first == second == snapshot(mem):
                        last_stamp = stamp
                        frames += 1
                        log.write(f'{counter} ' + ' '.join(map(str, values)) + '\n')
            except (OSError, struct.error):
                pid = None
            time.sleep(0.002)
        log.write(f'# exit {process.returncode} frames {frames}\n')
    if status:
        status.write_text('exit')


if __name__ == '__main__':
    sys.exit(main())
