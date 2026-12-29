#!/usr/bin/env python3
"""Play recorded battles in the original and the rebuilt EXE, silently, and compare frames.

    scripts/repo-python scripts/semantic/replay_smoke.py [NAME_SUBSTRING...]

Needs Xvfb, xdotool, the DATs in build/game-link/local-data, and a fixture in
build/game-link/smoke-fixture (config.dat, configex.ini, score.dat, Profile/ and
the replays in Replay/). The rebuilt image is the default application build.
No sound reaches the host: Wine's ALSA output goes to a null device. Disabling
the audio drivers altogether makes TH105 exit. Allow about two minutes per
replay, and do not build TH105 at the same time: under load the tracer can read
a torn frame, which shows up as an isolated one-frame difference. Rerun that
replay by name to confirm before investigating.
"""
import os
from pathlib import Path
import shutil
import signal
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
FIXTURE = ROOT / 'build/game-link/smoke-fixture'
WORK = ROOT / 'build/game-link/smoke-run'
BUILD = ROOT / 'build/game-link/application'
DATA = ROOT / 'build/game-link/local-data'
DISPLAY = ':193'
CAPTURE_FRAMES = 1000
MIN_COMMON_FRAMES = 900  # Allow some missed samples in the roughly 1000-frame window.


def stage(role, replay):
    directory = WORK / role
    if directory.exists():
        shutil.rmtree(directory)
    (directory / 'Replay').mkdir(parents=True)
    image = ROOT / 'resources/th105.exe' if role == 'original' else WORK / 'th105-game.exe'
    shutil.copy(image, directory / 'th105.exe')
    for name in ('th105a.dat', 'th105b.dat', 'th105c.dat'):
        (directory / name).symlink_to(DATA / name)
    for name in ('config.dat', 'configex.ini', 'score.dat'):
        shutil.copy(FIXTURE / name, directory / name)
    shutil.copytree(FIXTURE / 'Profile', directory / 'Profile')
    shutil.copy(replay, directory / 'Replay' / replay.name)
    return directory


def stop_own_processes():
    """Kill what this runner started: processes in WORK or carrying its ALSA config."""
    marker = b'ALSA_CONFIG_PATH=' + str(WORK).encode()
    for entry in Path('/proc').iterdir():
        if not entry.name.isdigit() or int(entry.name) == os.getpid():
            continue
        try:
            environment = (entry / 'environ').read_bytes()
            directory = os.readlink(entry / 'cwd')
        except OSError:
            continue
        if directory.startswith(str(WORK)) or marker in environment:
            try:
                os.kill(int(entry.name), signal.SIGKILL)
            except OSError:
                pass


def press(env, name, pause=0.7):
    windows = subprocess.run(['xdotool', 'search', '--onlyvisible', '--name', '.'], env=env,
                             capture_output=True, text=True).stdout.split()
    if windows:
        subprocess.run(['xdotool', 'windowfocus', windows[-1]], env=env, capture_output=True)
    subprocess.run(['xdotool', 'keydown', name], env=env)
    time.sleep(0.12)
    subprocess.run(['xdotool', 'keyup', name], env=env)
    time.sleep(pause)


def play(role, replay, env):
    directory = stage(role, replay)
    out, status = WORK / f'{replay.stem}.{role}.log', WORK / 'status'
    out.unlink(missing_ok=True)
    status.unlink(missing_ok=True)
    source = ['--original'] if role == 'original' else ['--map', str(WORK / 'th105-game.map')]
    tracer = subprocess.Popen(
        [str(ROOT / 'scripts/repo-python'), str(ROOT / 'scripts/trace-battle-frames.py'), str(directory),
         *source, '--out', str(out), '--status', str(status)],
        env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    def scene():
        return status.read_text() if status.exists() else ''

    def wait_for(value, seconds):
        end = time.time() + seconds
        while time.time() < end and tracer.poll() is None:
            if scene() == value:
                return True
            time.sleep(0.5)
        return False

    try:
        end = time.time() + 120  # the opening scenes end at the title menu
        while time.time() < end and scene() != '2' and tracer.poll() is None:
            time.sleep(2)
            if scene() != '2':
                press(env, 'z', 1.0)
        assert scene() == '2', f'no title menu, scene {scene()!r}'
        time.sleep(3)
        for _ in range(6):
            press(env, 'Down')
        for _ in range(3):
            press(env, 'z', 1.5)
        assert wait_for('5', 90), f'no battle, scene {scene()!r}'
        end = time.time() + 120
        frames = 0
        while time.time() < end:
            if out.exists():
                with out.open() as trace:
                    frames = sum(line[0].isdigit() for line in trace)
            if frames >= CAPTURE_FRAMES or tracer.poll() is not None:
                break
            time.sleep(2)
        if frames < CAPTURE_FRAMES:
            raise AssertionError(f'{role} capture inconclusive: {frames}/{CAPTURE_FRAMES} frames')
    finally:
        stop_own_processes()
        try:
            tracer.wait(60)
        except subprocess.TimeoutExpired:
            tracer.kill()
    return out


def play_on_display(role, replay, env):
    for attempt in (1, 2, 3):
        stop_own_processes()
        display = subprocess.Popen(['Xvfb', DISPLAY, '-screen', '0', '1024x768x24', '-nolisten', 'tcp'],
                                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)
        time.sleep(2)
        try:
            assert display.poll() is None, 'Xvfb did not start'
            return play(role, replay, env)
        except AssertionError:
            if attempt == 3:
                raise
        finally:
            stop_own_processes()
            display.terminate()
            display.wait()


def main():
    replays = sorted((FIXTURE / 'Replay').glob('*.rep'))
    wanted = sys.argv[1:]
    replays = [r for r in replays if not wanted or any(w in r.name for w in wanted)]
    if not replays:
        print('no replays in', FIXTURE / 'Replay')
        return 2
    WORK.mkdir(parents=True, exist_ok=True)
    for name in ('th105-game.exe', 'th105-game.map'):
        shutil.copy(BUILD / name, WORK / name)
    sound = WORK / 'asound-null.conf'
    sound.write_text('pcm.!default { type null }\npcm.null { type null }\n')
    env = dict(os.environ, DISPLAY=DISPLAY, PULSE_SERVER='unix:/nonexistent/pulse',
               ALSA_CONFIG_PATH=str(sound), WINEDLLOVERRIDES='winepulse.drv,wineoss.drv=d')
    failed = 0
    for replay in replays:
        try:
            original = play_on_display('original', replay, env)
            rebuilt = play_on_display('rebuilt', replay, env)
            result = subprocess.run(
                [str(ROOT / 'scripts/repo-python'), str(ROOT / 'scripts/compare-battle-frames.py'),
                 '--min-common-frames', str(MIN_COMMON_FRAMES), str(original), str(rebuilt)],
                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            print(result.stdout.strip(), flush=True)
            failed += result.returncode != 0
        except AssertionError as error:
            print(replay.name, 'FAILED:', error, flush=True)
            failed += 1
    print('failed', failed)
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
