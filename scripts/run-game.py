#!/usr/bin/env python3
"""Stage and run the native TH105 build with private saves and original DATs."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import signal
import subprocess
import tempfile

from linked_pe import comparator
from shared_runtime import ROOT, command

GAME = ROOT / 'build/game-link/application/th105-game.exe'
STAGES = ROOT / 'build/game-link/run'
PREFIX = ROOT / '.analysis/game-link-smoke-wine'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--data-dir', type=Path, required=True,
                        help='directory containing th105a.dat, th105b.dat and the patch th105c.dat')
    parser.add_argument('--reference', action='store_true',
                        help='run the hash-verified original as a control instead of the build')
    parser.add_argument('--base-only', action='store_true',
                        help='skip th105c.dat; 1.06a code then runs against 1.00 character data')
    parser.add_argument('--seconds', type=int,
                        help='stop after this many seconds; a timeout is not a gameplay result')
    args = parser.parse_args()
    if args.seconds is not None and args.seconds < 1:
        parser.error('--seconds must be positive')

    if args.reference:
        target = comparator()
        target.verify_target()
        game = target.TARGET
    else:
        game = GAME
        if not game.is_file():
            parser.error(f'build missing: {game}; run scripts/probe-game-link.py first')
    archives = []
    for letter in 'ba':
        archive = args.data_dir / f'th105{letter}.dat'
        if not archive.is_file():
            parser.error(f'missing or invalid game archive: {archive}')
        archives.append(archive)
    # The executable mounts th105c.dat, the patch data, when it is present.
    patch = args.data_dir / 'th105c.dat'
    if patch.is_file() and not args.base_only:
        archives.append(patch)
    elif not args.base_only:
        print(f'warning: {patch} is missing; 1.06a code will run against 1.00 character data',
              flush=True)

    STAGES.mkdir(parents=True, exist_ok=True)
    stage = Path(tempfile.mkdtemp(prefix='reference-' if args.reference else 'rebuilt-', dir=STAGES))
    for source in archives:
        (stage / source.name).symlink_to(source.resolve())
    for name in ('profile', 'Replay'):
        (stage / name).mkdir()
    exe = stage / 'th105.exe'
    shutil.copyfile(game, exe)
    digest = hashlib.sha256(exe.read_bytes()).hexdigest()
    print(f'{game.relative_to(ROOT)} -> {exe.relative_to(ROOT)}\nSHA-256 {digest}', flush=True)

    log_path = stage / 'wine.log'
    with log_path.open('wb') as log:
        process = subprocess.Popen(command('wine', exe, prefix=PREFIX), cwd=stage,
                                   start_new_session=True, stdout=log, stderr=subprocess.STDOUT)
        try:
            status = process.wait(timeout=args.seconds)
        except subprocess.TimeoutExpired:
            print(f'Run stopped after {args.seconds} seconds.', flush=True)
            status = 124
        except KeyboardInterrupt:
            status = 130
        finally:
            if process.poll() is None:
                os.killpg(process.pid, signal.SIGKILL)
                process.wait()
    print(f'Wine log: {log_path.relative_to(ROOT)}', flush=True)
    return status


if __name__ == '__main__':
    raise SystemExit(main())
