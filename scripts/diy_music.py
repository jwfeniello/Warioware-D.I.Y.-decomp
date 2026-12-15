#!/usr/bin/env python3
"""Decode WarioWare: D.I.Y. music (records and microgame music) and export it as MIDI.

Format notes are in docs/diy_music_format.md.

    python scripts/diy_music.py dump  extract/usa/files/E/R/As/AS00.RP
    python scripts/diy_music.py tomid extract/usa/files/E/R/As/AS00.RP out.mid
    python scripts/diy_music.py tomid extract/usa/files/E/G/As/AS00.GP out.mid   # microgame (one pattern)
"""
import struct
import sys

STEPS = 32            # steps per pattern (16th notes, 8 beats)
PATTERN_SIZE = 0x114
EMPTY = 0xFF

# Lowest MIDI note (slot 0) of each instrument, from the SEQARC_INST* sequences in the SDAT.
# Slot n plays base + n. A few sound-effect instruments change pitch another way; the
# value here is still a reasonable reference for them.
INSTRUMENT_BASE = [43] + [55] * 47
INSTRUMENT_BASE[11] = 31   # Bass
INSTRUMENT_BASE[9] = INSTRUMENT_BASE[14] = INSTRUMENT_BASE[17] = 48
for i in (40, 41, 42, 44):
    INSTRUMENT_BASE[i] = 48
INSTRUMENT_BASE[43] = INSTRUMENT_BASE[45] = 60
INSTRUMENT_BASE[46] = 24
INSTRUMENT_BASE[47] = 31

INSTRUMENT_NAMES = [
    'Piano', 'Organ', 'Harpsichord', 'Melodica', 'Flute', 'Trumpet', 'Saxophone', 'Wood Flute',
    'Acoustic Guitar', 'Electric Guitar', 'Banjo', 'Bass', 'Violin', 'Marimba', 'Vibraphone', 'Timpani',
    'Star Drop', 'UFO', 'Alien', 'Robot', 'Rocket', 'Moon', 'Green Dude', 'Phone Dial',
    'Cat', 'Dog', 'Pig', 'Insects', 'Frog', 'Yoshi', 'Birds', 'Monkeys',
    'Do-Re-Mi Voice', 'Wah Dude', 'Opera Man', 'Soul Girl', 'Baby', 'Laughing Men', 'Kung-Fu Men', 'Humming',
    'Ding-Ding', 'Pong-Pong', 'Fah-Fah', 'Bong-Bong', 'Bing-Bing', 'Ting-Ting', 'Bling-Bling', 'Boon-Boon',
]
KIT_NAMES = ['Normal', 'Electric', 'Samba', 'Asian', 'Kitchen', 'Toy', 'Beat-Box', '8-bit']

# Rough General MIDI stand-ins, only used to make exported .mid files listenable.
GM_PROGRAM = [0, 19, 6, 22, 73, 56, 65, 75, 25, 29, 105, 33, 40, 12, 11, 47,
              98, 103, 54, 81, 103, 98, 54, 80, 123, 123, 123, 123, 123, 123, 123, 123,
              52, 53, 52, 53, 52, 52, 52, 52, 80, 80, 80, 80, 80, 80, 80, 80]
# Drum ids 0-13 -> GM percussion keys (0 kick, 1 snare, 2 closed hat, 3 open hat as inferred
# from the generator presets; the rest are guesses).
GM_DRUM = [36, 38, 42, 46, 49, 45, 47, 50, 39, 51, 56, 54, 37, 75]
VOLUME = [0, 32, 64, 96, 127]          # data_020b7d50
PAN = [-64, -32, 0, 32, 64]            # data_020b7d58


def lz11_decompress(src):
    if src[0] != 0x11:
        raise ValueError('not LZ11 data')
    size = src[1] | src[2] << 8 | src[3] << 16
    pos, out = 4, bytearray()
    while len(out) < size:
        flags = src[pos]
        pos += 1
        for bit in range(8):
            if len(out) >= size:
                break
            if not flags & (0x80 >> bit):
                out.append(src[pos])
                pos += 1
                continue
            a = src[pos]
            kind = a >> 4
            if kind == 0:
                length = (((a & 0xF) << 4) | (src[pos + 1] >> 4)) + 0x11
                disp = (((src[pos + 1] & 0xF) << 8) | src[pos + 2]) + 1
                pos += 3
            elif kind == 1:
                length = (((a & 0xF) << 12) | (src[pos + 1] << 4) | (src[pos + 2] >> 4)) + 0x111
                disp = (((src[pos + 2] & 0xF) << 8) | src[pos + 3]) + 1
                pos += 4
            else:
                length = kind + 1
                disp = (((a & 0xF) << 8) | src[pos + 1]) + 1
                pos += 2
            for _ in range(length):
                out.append(out[-disp])
    return bytes(out)


def load_file(path):
    """Return the decompressed file: 0x100-byte header + body."""
    raw = open(path, 'rb').read()
    return raw[:0x100] + lz11_decompress(raw[0x100:])


class Pattern:
    def __init__(self, b):
        self.raw = b
        self.tracks = [list(b[t * 32:(t + 1) * 32]) for t in range(4)]
        self.drums = [list(b[0x80 + r * 32:0x80 + (r + 1) * 32]) for r in range(4)]
        self.volume = list(b[0x100:0x105])     # index into VOLUME, [4] = drums
        self.pan = list(b[0x105:0x10A])        # index into PAN, [4] = drums
        self.instrument = list(b[0x10A:0x10E])
        self.kit = b[0x10E]


def parse_data(data):
    """Return (bpm, [Pattern]) for an unpacked record or microgame (header + body)."""
    kind = struct.unpack_from('<H', data, 0)[0]
    if len(data) == 0x2000:                     # record
        song = data[0x100:]
        tempo, count = song[1], song[2]
        pats = [Pattern(song[7 + i * PATTERN_SIZE:7 + (i + 1) * PATTERN_SIZE]) for i in range(count)]
        return 60 + 10 * tempo, pats
    if len(data) == 0x10000:                    # microgame: the song at 0xB95A
        song = data[0xB95A:]
        count = min(max(song[2], 1), 2)
        return 60 + 10 * song[1], [Pattern(song[7 + i * PATTERN_SIZE:7 + (i + 1) * PATTERN_SIZE])
                                   for i in range(count)]
    raise ValueError(f'unknown file (type {kind:#x}, {len(data):#x} bytes)')


def parse(path):
    """Return (bpm, [Pattern]) for a record (.RP) or microgame (.GP) file."""
    return parse_data(load_file(path))


def describe(bpm, pats):
    lines = [f'{bpm} BPM, {len(pats)} pattern(s)']
    for i, p in enumerate(pats):
        names = ', '.join(INSTRUMENT_NAMES[x] if x < 48 else str(x) for x in p.instrument)
        lines.append(f'pattern {i}: [{names}] kit={KIT_NAMES[p.kit] if p.kit < 8 else p.kit} '
                     f'vol={p.volume} pan={p.pan}')
        for t, row in enumerate(p.tracks):
            lines.append(f'  T{t + 1} ' + ''.join(' .' if v == EMPTY else f'{v:2d}' for v in row))
        for r, row in enumerate(p.drums):
            lines.append(f'  D{r + 1} ' + ''.join(' .' if v == EMPTY else f'{v:2d}' for v in row))
    return '\n'.join(lines) + '\n'


def dump(path):
    print(f'{path}: ' + describe(*parse(path)), end='')


def _varlen(n):
    out = [n & 0x7F]
    n >>= 7
    while n:
        out.append(0x80 | (n & 0x7F))
        n >>= 7
    return bytes(reversed(out))


def to_midi(path, out_path):
    to_midi_data(*parse(path), out_path)


def to_midi_data(bpm, pats, out_path):
    tpq, step_ticks = 96, 24
    events = []   # (tick, order, bytes)
    for ch in range(4):
        events.append((0, 0, bytes([0xC0 | ch, GM_PROGRAM[pats[0].instrument[ch] % 48]])))
        # Exact D.I.Y. instrument, read back by the port's MIDI import.
        tag = f'wwdiy inst {ch} {pats[0].instrument[ch]}'.encode()
        events.append((0, 0, bytes([0xFF, 0x01, len(tag)]) + tag))
    tag = f'wwdiy kit {pats[0].kit}'.encode()
    events.append((0, 0, bytes([0xFF, 0x01, len(tag)]) + tag))
    for i, p in enumerate(pats):
        base = i * STEPS * step_ticks
        for ch in range(4):
            if i and p.instrument[ch] != pats[i - 1].instrument[ch]:
                events.append((base, 0, bytes([0xC0 | ch, GM_PROGRAM[p.instrument[ch] % 48]])))
            events.append((base, 0, bytes([0xB0 | ch, 7, VOLUME[min(p.volume[ch], 4)]])))
            events.append((base, 0, bytes([0xB0 | ch, 10, 64 + PAN[min(p.pan[ch], 4)]])))
            row = p.tracks[ch]
            steps = [s for s in range(STEPS) if row[s] != EMPTY]
            for k, s in enumerate(steps):
                # A note rings until the next note on the same track (the game restarts the
                # same sound handle), capped at 8 steps here as a stand-in for the sample decay.
                nxt = steps[k + 1] if k + 1 < len(steps) else STEPS
                length = min(nxt - s, 8) * step_ticks
                note = INSTRUMENT_BASE[p.instrument[ch] % 48] + row[s]
                t = base + s * step_ticks
                events.append((t, 1, bytes([0x90 | ch, note, 100])))
                events.append((t + length, 0, bytes([0x80 | ch, note, 0])))
        events.append((base, 0, bytes([0xB9, 7, VOLUME[min(p.volume[4], 4)]])))
        for row in p.drums:
            for s in range(STEPS):
                if row[s] != EMPTY:
                    t = base + s * step_ticks
                    key = GM_DRUM[row[s] % 14]
                    events.append((t, 1, bytes([0x99, key, 100])))
                    events.append((t + step_ticks, 0, bytes([0x89, key, 0])))
    events.sort(key=lambda e: (e[0], e[1]))
    trk = bytearray(b'\x00\xFF\x51\x03' + (60000000 // bpm).to_bytes(3, 'big'))
    last = 0
    for t, _, ev in events:
        trk += _varlen(t - last) + ev
        last = t
    trk += b'\x00\xFF\x2F\x00'
    with open(out_path, 'wb') as f:
        f.write(b'MThd' + struct.pack('>IHHH', 6, 0, 1, tpq))
        f.write(b'MTrk' + struct.pack('>I', len(trk)) + trk)


if __name__ == '__main__':
    if len(sys.argv) >= 3 and sys.argv[1] == 'dump':
        for p in sys.argv[2:]:
            dump(p)
    elif len(sys.argv) == 4 and sys.argv[1] == 'tomid':
        to_midi(sys.argv[2], sys.argv[3])
    else:
        print(__doc__)
        sys.exit(1)
