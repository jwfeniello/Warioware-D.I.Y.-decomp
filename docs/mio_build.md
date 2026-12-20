# Making a .mio game without the game's editor

`scripts/mio_build.py` builds a `.mio` file from pictures, music and text:

```
python scripts/mio_build.py "test_mio_games/source/Firefly Jar" -o firefly.mio
```

![Firefly Jar: fireflies to tap, two on their way, won](firefly_jar.png)

Drop the file on the [port](../port/README.md)'s window to put it on the
D.I.Y. Shop's shelf. A file that is made this way is an ordinary creation: the
format has no signature, only two sums of bytes ([format](mio_format.md)).

The folder it reads is the one `scripts/mio_dump.py` writes, so any game can be
unpacked, changed and built again. A new game needs these files (only
`info.txt` has to be there):

| File | What |
| --- | --- |
| `info.txt` | title, author, command, length |
| `rules.txt` | objects, AI and win conditions |
| `background.png` | 192 x 128 |
| `objects/01 NAME/art1_frame1.png` | object 1-15, art 1-4, frame 1-4; 16, 32, 48 or 64 pixels square, one size per object |
| `music.txt` or `music.mid` | 8 beats, looped |
| `preview.png` | the picture on the package, 96 x 64; drawn from the start of the game when missing |

Colours are matched to the game's 14; transparent pixels stay empty. All art
together may use 256 blocks of 16 x 16 pixels (a 64 x 64 frame is 16 of them).
Records need `info.txt` with `Kind: record` and music of up to 24 x 8 beats,
comics `Kind: comic` and `panel1.png` to `panel4.png` (192 x 128, black and
white).

## info.txt

```
Kind: game
Title: Firefly Jar
Brand: No Editor
Author: mio_build
Description: Fill the jar!|Mind the wasp...
Package: design 3, colour 6, logo style 2, logo colour 1
Command: Catch!
Length: long
```

The editor allows 12 characters for the title and the command and two lines of
18 for the description (`|` starts the second). `Length` is `short` (8 beats),
`long` (16) or `untimed`: no bomb, and the game goes on until it is won or lost.
The cartridge keeps that one for its boss games and the editor does not offer it. The other lines `mio_dump.py` prints (Number, Shipped, Origin,
Made on, Parts lock, Rules lock, Sales) are read too and may be left out.

## rules.txt

The wording is the AI editor's. Lines that start with `#` are remarks.

```
Win when any group holds (every entry of the group):
  group 1: "Firefly" switch is ON and "Wasp" switch is OFF

Object 1: "Firefly" (32x32, layer 1 from the front)
  Start: set art to art 1 and loop, fast
  Start: locate within area (20, 20)-(172, 60), trying not to overlap
  AI 1: when "Firefly" is tapped & while game is not yet lost
        - turn switch ON
        - play Coin sound effect
```

- Up to 6 groups of up to 6 switches; a game without a group cannot be won.
- An object is in the game only with both `Start` lines: its art and its place.
- Up to 5 AIs an object, each with up to 6 triggers (joined by `&`, all have
  to hold) and 6 actions.
- Layer 1 is drawn on top. The size in the brackets is only a remark.
- Positions are pixels from the top left of the 192 x 128 stage and may lie
  outside it (-512 to 511). Times are beat-quarter from 1-1.
- `"NAME"` is any object, `object 3` one by number. `"ME"` below has to be the
  object the AI belongs to.
- *speed* is slowest, slow, normal, fast or fastest. *AREA* is
  `area (x, y)-(x, y)`. *HOW* is `anywhere` or `trying not to overlap`.

**Start**

- `set art to art 1 and hold`; `... and play, speed`; `... and loop, speed`
- `locate at (x, y)`
- `locate within AREA, HOW`
- `attach to "NAME"`; `attach to "NAME" (+x, -y)`

**Triggers** ("when" goes off once, "while" holds as long as it is true)

- `when "ME" is tapped`; `when the stage is tapped`
- `when time 3-1 is hit`; `when a time from 2-1 to 4-4 is hit` (picked at random)
- `when "ME" touches "NAME"`; `when "ME" touches AREA`
- `while "ME" overlaps "NAME"`; `while "ME" overlaps AREA`
- `when "NAME" switch turns ON`; `while "NAME" switch is ON`; the same with `OFF`
- `while art is set to "ME" art 2`; `when art finishes playing`
- `when game is won`, `when game is lost`, `while game has been won`,
  `while game has been lost`, `while game is not yet won`,
  `while game is not yet lost`

**Actions**

- `go east, speed` (north, north-east, ... or `some direction`);
  `go east from (x, y), speed`; `go east from "NAME" (+x, -y), speed`
- `go to (x, y), speed`; `go from (x, y) to (x, y), speed`
- `stop traveling`
- `jump to (x, y)`; `jump to somewhere in AREA, HOW`
- `jump to "NAME" (+x, -y) and stay attached`
- `swap places with "NAME"`
- `roam (STYLE) within AREA, HOW, speed`: wiggle, insect, reflect or bounce
- `target "NAME" (+x, -y), speed` (follows it)
- `turn switch ON`; `turn switch OFF`
- `end game in a loss`
- `change art to art 2 and hold` (or play, loop, as at the start); `stop playing art`
- `play Coin sound effect`: the 64 names are `SOUNDS` in `scripts/mio_dump.py`
- `activate flash effect`: flash, shake, confetti or freeze

## Music

`music.txt` is the editor's grid: four tracks of notes 0-24 (semitones above
the instrument's lowest note) and up to four drums (0-13) at once, 32 steps of
two characters, `.` for none. Tempos are 60, 70, ... 240 BPM. See the example
and [diy_music_format.md](diy_music_format.md). Without it, `music.mid` is
fitted to the grid the way the port's MIDI import does it. `music.txt` wins when
both are there, so delete it to use a changed MIDI file. A MIDI file gives each
track one instrument for the whole song; only `music.txt` can change it.

## Doing more than the editor can

![Neon Run: a shooter that flies into the screen](neon_run.gif)

`test_mio_games/source/Neon Run` is a shooter in "3D", on an engine without scaling,
rotation or variables. `make_art.py` there draws its pictures and writes its
rules. What it relies on:

- **Pictures from a program.** The floor is a checkerboard in perspective with
  4 frames that loop exactly. Fireballs are drawn at four sizes.
- **Shared art.** Frames may use the same blocks, also between objects, and the
  builder packs them that way: four fireballs cost as much as one. A creation
  like this is best not changed in the game's paint screen, which probably
  expects every frame to have its own blocks.
- **Objects with two jobs.** The four pieces of the floor are the buttons that
  steer the ship. The boss lies behind them, so it can sink below the horizon.
- **Counting.** An object has one switch and no number, but the art it shows
  can be tested: the gauge's four arts and its switch count five hits.
- **Timers.** `when art finishes playing` after `play` goes off again and again
  (it needs at least two frames, and a loop never finishes): it fires the ship's gun and ends the boss's flicker.

### A maze in the first person

![Crypt Escape: through the maze to the key and out](crypt_escape.gif)

`test_mio_games/source/Crypt Escape` is a maze with turning, walking, a map, a key and a
ghost. It uses all 15 objects and all 256 art blocks, and what is on the
screen follows from the map; no view is written down anywhere. How:

- **The map is memory.** Contact is tested by the pixel, with the picture an
  object shows at that moment. So the little map below the view is also the table
  of walls, and anything that lies on it can ask "is there a wall here?".
- **Sensors.** The player is a dot on the map. Four more dots are attached to it:
  one ahead, two ahead, left and right. Each turns its switch off every tick and,
  in a later AI, on again while it overlaps the map. All triggers of a tick are
  tested before any action runs, and of two actions on a switch the last counts,
  so the others only ever see the result.
- **A compass of two switches.** North, east, south and west are 0 to 3 in binary.
  Two objects that had no use for their switch carry the bits: the torch and the
  map itself. Every sensor has one AI for each direction, which moves it to its
  side of the dot; its fifth AI is the test.
- **Walking is one action**, whatever the direction: the dot swaps places with the
  sensor ahead of it.
- **The view is three columns** of 64 x 64, side by side and also the buttons. The
  outer two show a wall or an archway by the switches of their sensors. The middle
  one always shows a wall. A way ahead is a 32 x 32 patch on it, and a wall behind
  that way is a patch on the patch, which costs far less than whole pictures.
- **A step moves everything.** All three columns play two pictures from between the
  rooms, then show the new room. A step that moves only a part of the view looks
  broken. So that nothing changes halfway, one object keeps the time: its switch
  is on while its own art plays, and until then the others leave their art alone.
- **A hole for the torch.** The flame burns behind the middle column, which has a
  hole for it only in its picture at rest. No rule has to hide it during a step.
- **The ghost** is a dot on the map that targets the player, through the walls. Its
  own art is its clock: it glides for 8 ticks, then rests for 3 seconds. When it
  lies on the sensor ahead, it stands in front of the player and the torch goes out.

`make_art.py` ray traces the rooms and the ghost; it is also where the maze is
drawn, as text.

## How far it has been checked

- 49 games, 20 records and 8 comics were unpacked, built again and unpacked
  again without a difference. The cartridge's own rule decoder, run in an
  emulator, sets up the same objects and contact shapes from the rebuilt games;
  the only rule fields that differ are ones their kind of rule does not use.
- The three examples were built this way and played in the port, to a win and
  to a loss. They have not been tried on a real DS.
- Not kept, because the game does not need them: the editing time, the week by
  week sales, the thumbnail's random seed and the id in the last 16 bytes of
  the header.
