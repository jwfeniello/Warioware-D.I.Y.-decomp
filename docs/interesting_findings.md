# Interesting findings

Leftovers, hidden things, bugs and curiosities found while decompiling the USA
version (UORE). Everything here comes from reading the code and the ROM's files.
Guesses say *probably*, and unless an entry says otherwise it has not been tried
in the running game.

## Developer leftovers

### A debug boot menu's buttons

![Grey buttons with kanji and letters](debug_boot_icons.png)

`E/Game/BootDebugC` holds 30 little buttons that nothing in the code loads. They
are *probably* from a menu the developers used to jump straight to any screen:

| Buttons | *Probably* |
| --- | --- |
| 主 工 店 宅 会 設 | main, factory, shop, house, company, settings: the screens of the town |
| small G + H G S C O B, M + H, R + H E | the makers. The game's own names follow the same pattern: `CGTGEditor` is the graphics editor, `CGTSEditor` the music editor, `CMTHome` the comic maker |
| small S + G M R B | parts of the shop (G, M and R are games, comics and records) |
| ブラウザ, DATA | "browser" and data |
| JM, MN, TV, NV, OB, AS | the stages: Jimmy T, Mona, TV, 9-Volt, Orbulon, Ashley |
| EV, SR | event (the tutorials) and staff roll |

The menu itself is gone. The scene the game starts in is still called `CBoot`,
and all it does now is lead to the title screen. That is *probably* where the
menu was.

### A debug font

![White capital letters, numbers and symbols on blue](debug_font.png)

`E/Common/DebugFont` is a plain 8x8 font with capitals, numbers and symbols
(with a ¥ where the backslash would be). Nothing loads it.

### "THIS IS FINAL VERSION!"

`E/Game/Revision.txt` contains that one line and nothing else. The game never
reads it.

### 21 test tutorials

The lessons are small script files (`E/E/Tut*.E`). The ROM has 107 of them, but
the game's list only names 86. The other 21 are tests that cannot be started:
`Tut00Test1` to `Tut30Test1` and `TutDemoTest1` to `TutDemoTest3`. The biggest,
`Tut00Test1`, has 427 commands. Some of them still point at lines from the
finished lessons.

### An unused yellow TV

The TV stage changes colour with the mode: blue for test play, orange for ultra
hard, green for mirror, and so on. A sixth set, yellow (`GPSg`), has one tile file
and no sprites. Only play sets that the shop has no text for ask for it.
See [stages.md](stages.md).

### Japan-only Wi-Fi setup

The Wi-Fi settings still contain the screens for "Rakuraku", a one-button router
setup used in Japan. In the USA version the code is there, but its English
messages are blank.

## Hidden input

### Record numbers in a friend's crate

In the Distribution Center, look at a product in a friend's Storage Crate and hold
**SELECT + Down + L + R + X**. The game writes the product's record and file
numbers on the screen as four groups of five digits, *probably* so that a product
could be reported. It needed the official servers, which have closed.

### Soft reset

**L + R + START + SELECT** restarts the game, except while it is busy (saving, for
example).

### A third game length

The editor makes short games (8 beats) and long ones (16). The length byte has a
third value, *untimed*: no bomb, and the game runs until it is won or lost. Only
the five boss games on the cartridge have it (Bread Trap, Reflecting, Fly 'n'
Fall, Blooper and Wily Tiles), but the game takes it from any file. Tried in the
port: [Crypt Escape](mio_build.md#a-maze-in-the-first-person) is a homemade game
that uses it.

## Bugs in the original game

- **Mona runs out of luck at level 10.** Between levels Mona sells a random golden
  product, with better odds for the expensive ones as the level rises. The odds
  table has 9 rows, and from the 10th level on the game reads a tenth. What it finds
  there is the text of a class name (`5CGPMn`), which as numbers means "always the
  seventh product": Gold Statue 3, every time.
- **A game without win conditions cannot be won.** The check only looks at win
  conditions that exist, so with none there is nothing to fulfil.
- **The friend list code leaks.** GameSpy's `gpiDeleteBuddy` clears a pointer and
  then reads through it on the next line, so a list it should free never is.
- **The certificate check that always says yes.** GameSpy's web code has a function
  to check a server's certificates. In this version it returns "valid" without
  looking.
- **A sprite is missing from the opening.** In the black scene of the opening,
  sprites pop up one after the other. The code shows number 4 twice and number 5
  never, although it tidies number 5 up with the others afterwards. It looks like a
  copied line where one number was not changed.
- **A missing pair of brackets.** The code that finds all pixels of one colour in a
  16-colour picture says `pixel & 0xf == color`. C reads that as
  `pixel & (0xf == color)`, so the test works for hardly any colour.
- **The balloon text scrolls unevenly.** The speech balloons of the lessons scroll
  their text up by two pixels at a time, but columns that do not fill a whole tile
  move by one row only, so the edges of the text lag behind the middle.

## How things really work

- **Shop sales are simulated.** Each of your games gets a hidden rating from its
  art, music and rules, and each part also counts the time you spent in that editor,
  up to three hours. Every day a game under 12 weeks old makes 10 to 30 tries to
  sell a copy. The number of tries comes from a fixed list of 84 days that repeats;
  the chance depends on the rating and the game's age.
  See [game_menus.md](game_menus.md).
- **The lessons are played back.** When Wario's hand shows you how to draw, the game
  replays recorded stylus strokes into the real editor, as if you were drawing.
- **The level-up scenes are little toys.** In Ashley's, each touch puts another of 17
  masks on her, and the first is never a scary one. Mona's most expensive product,
  at $10,000,000, is a golden toilet roll.
- **The name of the game is in the save.** Save files carry the marker `DSMIO_S`. "MIO"
  is *probably* "Made in Ore", the Japanese title, which is also where the `.mio`
  files come from ([their format](mio_format.md)).

Found something else? Pull requests are welcome.
