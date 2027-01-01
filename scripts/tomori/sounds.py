"""Her stage sounds, synthesized: clappers, lantern bell, paper, drum."""
import struct

import numpy as np

RATE = 44100
rng = np.random.default_rng(5)


def time(seconds):
    return np.arange(int(RATE * seconds)) / RATE


def noise(seconds, low, high):
    n = int(RATE * seconds)
    spectrum = np.fft.rfft(rng.normal(size=n))
    f = np.fft.rfftfreq(n, 1 / RATE)
    spectrum *= np.exp(-np.maximum(0, low - f) / (low * .3 + 1)) * np.exp(-np.maximum(0, f - high) / (high * .2))
    out = np.fft.irfft(spectrum, n)
    return out / np.abs(out).max()


def tones(seconds, parts):
    t = time(seconds)
    return sum(a * np.sin(2 * np.pi * f * t) * np.exp(-t * d) for f, a, d in parts)


def mix(length, *layers):
    out = np.zeros(int(RATE * length))
    for start, gain, layer in layers:
        at = int(start * RATE)
        part = layer[:len(out) - at]
        out[at:at + len(part)] += gain * part
    return out


def clapper():
    """Two hardwood blocks."""
    return tones(.35, [(1180, 1, 34), (1730, .8, 42), (2650, .5, 60), (3900, .3, 90), (590, .5, 38)]) + np.pad(noise(.02, 1500, 7000), (0, int(RATE * .35) - int(RATE * .02))) * .8


def flutter(beats, seconds):
    t = time(seconds)
    return noise(seconds, 900, 5200) * (np.sin(2 * np.pi * beats / seconds / 2 * t) ** 2) ** 2 * np.exp(-t * 2.2 / seconds)


def sweep(seconds, low, high, attack=.3):
    t = time(seconds) / seconds
    return noise(seconds, low, high) * np.where(t < attack, t / attack, ((1 - t) / (1 - attack)) ** 1.6)


def drum(seconds=.7, pitch=72):
    t = time(seconds)
    return np.sin(2 * np.pi * (pitch * t + pitch * .09 * (1 - np.exp(-t * 24)))) * np.exp(-t * 6.5) + .35 * np.exp(-t * 55) * noise(seconds, 200, 1800)


def bell(pitch=1320, seconds=1.1):
    return tones(seconds, [(pitch, .7, 4.2), (pitch * 2.01, .4, 6), (pitch * 2.98, .22, 9), (pitch * 4.2, .12, 15)])


def growl():
    t = time(.42)
    wave = np.sign(np.sin(2 * np.pi * (150 * t - 110 * t * t))) * .35 + noise(.42, 150, 1400) * .8
    return wave * np.minimum(1, t / .03) * np.exp(-t * 7)


SOUNDS = {
    0: mix(.3, (0, 1, flutter(4, .28))),                                                          # paper butterflies
    1: mix(.6, (0, .9, sweep(.5, 500, 4200, .2)), (0, .25, bell(880, .5))),                        # window flower
    2: mix(.45, (0, .9, clapper()), (.02, .5, drum(.4, 110))),                                     # lantern set down
    3: mix(1.1, (0, .8, bell()), (0, .5, sweep(.5, 300, 2600, .15))),                              # lantern lit
    4: mix(.5, (0, .9, growl()), (.13, 1, clapper())),                                             # the fox bites
    5: mix(.7, (0, 1, flutter(7, .65)), (0, .3, sweep(.6, 250, 1200))),                            # the bird flies
    6: mix(.5, (0, .9, sweep(.34, 250, 3200, .75)), (.24, .6, flutter(3, .22))),                   # changing places
    7: mix(.35, (0, .8, sweep(.2, 2500, 9000, .15)), (.01, .3, bell(2900, .3))),                   # needle
    8: mix(.8, (0, .9, clapper()), (0, .5, bell(2350, .7)), (.05, .6, drum(.5, 95))),              # a shadow is pinned
    9: mix(1.2, (0, 1, sweep(.6, 200, 2400, .55)), (.45, .7, drum(.75, 50))),                      # the lantern is blown out
    10: mix(1.0, (0, .9, clapper()), (.16, .7, clapper()), (.28, .8, clapper()), (.38, .9, clapper()), (.46, 1, clapper())),  # cards
    11: mix(.9, (0, 1, drum(.8, 62)), (0, .6, sweep(.4, 300, 3000, .05)), (.02, .4, flutter(5, .5))),  # a shadow bursts
    12: mix(.5, (0, .9, sweep(.3, 1200, 6000, .05)), (0, .5, clapper())),                          # the lantern is knocked out
    13: mix(1.3, (0, .5, sweep(1.2, 150, 900, .8)), (.0, .5, drum(.5, 60)), (.3, .6, drum(.5, 60)), (.6, .7, drum(.5, 60)), (.9, .8, drum(.4, 60))),  # the parade
    14: mix(1.3, (0, .9, sweep(.8, 200, 1700, .7)), (.5, 1, drum(.8, 44)), (.5, .8, clapper())),    # the curtain
}


def files():
    """number -> a .cv3 file: wave format, byte count, samples."""
    out = {}
    for number, wave in SOUNDS.items():
        data = (np.tanh(wave / np.abs(wave).max() * 2.2) * 27000).astype('<i2').tobytes()
        out[number] = struct.pack('<HHIIHHHI', 1, 1, RATE, RATE * 2, 2, 16, 0, len(data)) + data
    return out
