# .mio files: saved games, records and comics

A `.mio` file is one creation exactly as the save keeps it: a 0x100-byte
header and a body. The game's own files in the ROM (`E/G/*/*.GP` games,
`E/R/*/*.RP` records, `E/M/*/*.MP` comics) are the same with the body
compressed.

| Kind | Header `0xA4` | Size | Body |
| --- | --- | --- | --- |
| game | 0 | 0x10000 | background, art, objects, AI, win conditions, one phrase of music, thumbnail |
| record | 1 | 0x2000 | a song of up to 24 phrases |
| comic | 2 | 0x3800 | four panels in black and white |

Tools:

- `python scripts/mio_dump.py FILE.mio` unpacks one into pictures, MIDI and
  text; the AI comes out in the editor's own words.
- `python scripts/mio_build.py FOLDER` makes one from such a folder, or from
  nothing: see [mio_build.md](mio_build.md).
- The [port](../port/README.md) adds dropped `.mio` files to the shop's
  shelves and exports them with F7.
- `python scripts/messages.py` prints the game's texts, the source of most
  names below.

The C types are `CreationHeader` ([save.h](../include/wwdiy/save.h)) and the
`GAME_*` offsets, `SavedObject` and `SavedRules`
([microgame.h](../include/wwdiy/microgame.h)). All numbers are little-endian,
all texts UTF-8 and zero-terminated. A *day* counts from 2000-01-01.

## Header

| Offset | Size | Meaning |
| --- | --- | --- |
| `0x00`, `0x02` | 2, 2 | version, 0x11 (the game wants more than 0x10) |
| `0x04` | 4 | 0, or the packed size (header included) when the body is LZ11-compressed |
| `0x08` | 8 | `DSMIO_S` |
| `0x10` | 4 | sum of the header's bytes, with `0x04`, `0x10` and `0x14` as 0 |
| `0x14` | 4 | sum of the body's bytes |
| `0x18` | 4 | random seed for the thumbnail (objects that start at random places) |
| `0x1C` | 25 | title |
| `0x35` | 19 | brand |
| `0x48` | 19 | author |
| `0x5B` | 73 | description |
| `0xA4` | 1 | kind |
| `0xA5` | 1 | origin: 0 made in a MakerMatic, 1 Diamond Software, 2 a job or dojo technique, 3 a lesson, 4 NinSoft Store, 5 a design challenge's theme |
| `0xA6`-`0xA9` | 4 | package: shape, logo, colour, logo colour |
| `0xAC` | 2 | day it came to this save; sales run for 12 weeks from it |
| `0xB0` | 24 | copies sold in each of those weeks (the chart on the case's back) |
| `0xC8` | 6 | cleared and copied with them, otherwise unused |
| `0xCE` | 1 | a record's length in seconds |
| `0xCF` | 4 | four-letter code |
| `0xD4` | 4 | how many of the kind its maker had shipped before |
| `0xD8` | 2 | times it was passed on (0-999) |
| `0xDA` | 14 | who made it: MAC address, day and id of the save |
| `0xE8` | 1 | 1 when others may not import its parts |
| `0xE9` | 1 | 1 when a job or lesson does not allow the title to be changed |
| `0xEA` | 2 | sales rating 0-19, set when shipped |
| `0xEC` | 2 | its strongest side: 0 art, 1 music, 2 AI |
| `0xEE` | 2 | day it was shipped |
| `0xF0` | 16 | id of the cartridge's backup chip, *probably* |

`0xAA`, `0xAE` and `0xD3` are copied but never used.

The case prints the last fields as one number: kind letter, code, `0xD4` + 1
and `0xD8`, so `G-WARI-0006-000` is the sixth game of its maker. The code
follows from the brand (bank 0x20: `iorz`, `rofl`, `ttyl`, ...), except
`wari` for jobs, `mona`, `ashl`, ... for the built-in ones.

## Games

| Offset | Size | Meaning |
| --- | --- | --- |
| `0x0100` | 0x3000 | background: 192 x 128, 4-bit pixels in 8x8 tiles, 24 tiles a row, left pixel in the low half |
| `0x3101` | 1 | 1 while the game has no background |
| `0x3104` | 0x8000 | art: 256 blocks of 0x80 bytes |
| `0xB104` | 15 x 0x88 | the objects |
| `0xB8FC` | 15 | locks of the graphics editor, per object |
| `0xB95A` | 7 + 2 x 0x114 | music, laid out as a record's song ([format](diy_music_format.md)) |
| `0xBB89` | 15 x 720 | AI: per object, six groups of 120 bytes |
| `0xE5B9` | 6 x 6 | win conditions |
| `0xE5DD` | 25 | the command shown as the game starts ("Dodge!") |
| `0xE5F6` | 15 | object numbers, front first |
| `0xE605` | 1 | length: 0 short (8 beats), 1 long (16 beats), 2 untimed (only the five built-in boss games; the editor does not offer it) |
| `0xE606` | 15 | each object's place in that order |
| `0xE615` | 1 | 1 locks the AI |
| `0xEA6C` | 20 | frames spent on art, music and AI (three words), then test plays at `+0x0E`; the rating uses them |
| `0xEA80` | 0xC00 | thumbnail: 96 x 64, 4-bit tiles |
| `0xF680` | 5 | jobs: 1 for each part not painted yet |

All bytes not listed are 0 in the 49 games looked at; the second music pattern
is blank.

Pixels are 1-14 from `Menu/Misc/BNorm.NCLR`; 0 is empty: white on a
background, see-through on an object.

**Object** (0x88 bytes): size n at `+0` (the art is (n + 1) * 16 pixels
square), used at `+1`, name at `+2` (19 bytes), four arts of 0x1C bytes from
`+0x15`, and at `+0x85`, `+0x86` where it stood over the background in the
paint screen (signed, from the stage's centre). Characters U+0700-070E in a
name are the underlined numbers 1-15 that copies get, U+070F-0712 underlined
A-D, U+0713 a star, U+0714-0717 arrows.

**Art** (0x1C bytes): speed `+0`, number of cels `+1` (0-4), first art block
of each cel `+2`, name `+6`. A cel is (n + 1)^2 blocks in a row, read as one
picture of 8x8 tiles, (n + 1) * 2 tiles wide.

**AI.** A group is six triggers of 8 bytes and six actions of 12 bytes, each a
bit field. Group 0 is *Start* and has only two actions: the first art and the
place. The fields are in [microgame_engine.md](microgame_engine.md#saved-rule-bit-fields).
Triggers: 1 tap, 2 time, 3 contact, 4 switch, 5 art, 6 win/loss. Actions:
1 travel, 2 switch, 3 lose, 4 art, 5 sound effect, 6 stage effect.

**Win conditions.** Six groups of six bytes: low half 1 "switch is ON" or 2
"switch is OFF", high half the object. The game is won when every entry of any
one group holds. Without any it cannot be won.

## Records and comics

A record's song starts at `0x100`: see [diy_music_format.md](diy_music_format.md).

A comic has four panels of 192 x 128 pixels at `0x100 + panel * 0xC00`, one
bit a pixel (1 black) in 8x8 tiles, 24 a row, leftmost pixel in bit 7. `0x3100`
(4 bytes) tells which panels are drawn and `0x3104` (4 bytes) which are locked.

## In the save file

The save keeps creations in fixed blocks: games from 0x120000, records from
0x920000, comics from 0xA20000, each the size above. The shelves
(`SaveRecord.groupSlots`, 90 per kind) hold block numbers. See "Save data" in
[microgame_engine.md](microgame_engine.md#save-data).
