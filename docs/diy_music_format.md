# D.I.Y. music format (USA)

How WarioWare: D.I.Y. stores composed music, worked out from overlay 18 (the music editor), the main-code music player and the sound archive. `scripts/diy_music.py` decodes it and exports MIDI.

## Files

Records (`*.RP`) and microgames (`*.GP`) share one container: a 0x100-byte plain header, then the body compressed with Nintendo **LZ11** (`11 xx xx xx`, the 24-bit unpacked size).

| File | Unpacked size | Music |
| --- | --- | --- |
| Record | 0x2000 (`InitBlankRecord`, `02031ebc`, clears 0x2000) | song at +0x100 |
| Microgame | 0x10000 | one pattern at +0xB961 (`GetMicrogameMusicCell` `02031538`) |

The first halfword of the header is the type (0x11 for a record).

## Song (record +0x100)

| Offset | Meaning |
| --- | --- |
| +0 | option flag (`ToggleSongOptionButton`) |
| +1 | tempo index t: **BPM = 60 + 10·t** (0–18 seen; default 6 = 120) |
| +2 | number of patterns used (1–24); length in seconds = count·480/BPM |
| +3..5 | 0 in every built-in record |
| +6 | 24 |
| +7 | 24 patterns × 0x114 bytes, played in order |

## Pattern (0x114 bytes)

A pattern is **32 steps of 16th notes = 8 beats** (two 4/4 bars). Microgame music is exactly one pattern, looped.

| Offset | Size | Meaning |
| --- | --- | --- |
| 0x000 | 4×32 | melodic tracks 1–4. One signed byte per step: note slot 0–24, or -1 (0xFF) for no note |
| 0x080 | 4×32 | rhythm track: up to 4 simultaneous hits per step, each a drum id 0–13 or -1. The editor packs hits into the lowest rows and removes duplicates (`RemoveDuplicateDrumNotes`) |
| 0x100 | 5 | volume index per track (4 melodic + rhythm): 0–4 → 0, 32, 64, 96, 127. Default 3 |
| 0x105 | 5 | pan index: 0–4 → -64, -32, 0, +32, +64. Default 2 |
| 0x10A | 4 | instrument 0–47 per melodic track |
| 0x10E | 1 | drum kit 0–7 |
| 0x10F | 5 | usually 0. 0x110 is set to 1 for a blank pattern (`InitBlankMusicPattern` `0202e688`); in built-in records 0x110–0x113 sometimes hold note-like values (11–21). Meaning unknown; importer writes 0 |

## Playback

`PlayMicrogameMusicStep` (`02033c84`) runs once per step. Each track has one sound handle. A note starts a short pre-made sequence on that handle:

* melodic: `NNS_SndArcPlayerStartSeqArcEx(handle, …, seqArc = inst/8, index = (inst%8)·25 + slot)`
* rhythm: seqArc 6, index = kit·14 + drum id

Volume and pan come from the tables above, and the tempo ratio is BPM/120. A note's length is fixed by its instrument (the sequence holds one note, 10–144 ticks at 48 per beat). A new note on the same track cuts off the previous one, so every track is **monophonic with no note lengths**: only onsets matter.

## Instruments

48 melodic instruments in six groups of eight (names from `MesgGTSEB.bmg`):

| # | Group |
| --- | --- |
| 0–7 | Piano, Organ, Harpsichord, Melodica, Flute, Trumpet, Saxophone, Wood Flute |
| 8–15 | Acoustic Guitar, Electric Guitar, Banjo, Bass, Violin, Marimba, Vibraphone, Timpani |
| 16–23 | SF: Star Drop, UFO, Alien, Robot, Rocket, Moon, Green Dude, Phone Dial |
| 24–31 | Creatures: Cat, Dog, Pig, Insects, Frog, Yoshi, Birds, Monkeys |
| 32–39 | Voice: Do-Re-Mi Voice, Wah Dude, Opera Man, Soul Girl, Baby, Laughing Men, Kung-Fu Men, Humming |
| 40–47 | 8-bit: Ding-Ding, Pong-Pong, Fah-Fah, Bong-Bong, Bing-Bing, Ting-Ting, Bling-Bling, Boon-Boon |

Slot n plays MIDI note base+n, where base is G3 (55) for most instruments. The exceptions are Piano 43, Bass 31, Boon-Boon 31, Bling-Bling 24, several 8-bit voices 48/60, and some sound effects that keep one key and change pitch another way (see `INSTRUMENT_BASE` in the tool). These are the sequence note numbers. The real pitch also depends on each bank sample's root key, which hasn't been checked by ear yet.

Drum kits (0–7): Normal, Electric, Samba, Asian, Kitchen, Toy, Beat-Box, 8-bit, with 14 sounds each. The music generator's presets put id 0 on downbeats, 1 on backbeats and 2 on every 8th, so **0 = kick, 1 = snare, 2 = closed hi-hat**; 3 is probably the open hi-hat. Ids 4–13 are not identified yet.

## Writing music (for MIDI import)

* Quantize note onsets to a 16th-note grid and pick the nearest BPM of the form 60 + 10·t.
* Up to 4 melodic voices: split chords across tracks, keeping each track to one note per step.
* Each track covers 25 semitones from its instrument's base. Transpose by octaves to fit, as `ComputeOctaveShiftTowardPitch` does.
* Up to 4 drum hits per step; map GM percussion onto drum ids.
* At most 24 patterns = 192 beats.
* Microgame music is a single 8-beat pattern.
