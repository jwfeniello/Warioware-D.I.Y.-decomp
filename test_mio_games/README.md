# Test .mio games

These three games are **tests**. They were made to find out whether a WarioWare:
D.I.Y. game can be built without the in-game editor, and how far the engine can be
pushed. They are not part of the original game or of the decompilation, and nothing
else in this repository needs them.

All art, rules and music are original, and were made by a program or written as text.

| File | What it is | What it tests |
| --- | --- | --- |
| `Firefly Jar.mio` | Tap the three fireflies, leave the wasp alone. | The builder itself: a small, ordinary microgame. |
| `Neon Run.mio` | A shooter that flies into the screen. Tap a lane to dodge, shoot out the eye. | Fake 3D, shared art, counting hits without variables. |
| `Crypt Escape.mio` | A maze in the first person. Find the key, then the way out, and stay away from the ghost. | All 15 objects, all 256 art blocks, and the "untimed" length that the editor does not offer. |

![Crypt Escape](../docs/crypt_escape.gif)

## Playing them

Start the [port](../port/README.md), drop a `.mio` file on its window, then go to
D.I.Y. Shop > Games > D.I.Y. Games.

In Crypt Escape, tap the left or right of the view to turn and the middle to walk.
On the map you are red, the key is yellow, the way out is green and the ghost is
blue-green.

## What to expect

- They have only been played in the port, not on a real DS.
- Do not edit the art of Neon Run or Crypt Escape in the game's paint screen:
  their frames share art blocks, which the editor probably does not expect.
- They are experiments, so the difficulty is not finely balanced.

## Building them

`source` has the pictures, rules and music of each game:

```
python scripts/mio_build.py "test_mio_games/source/Crypt Escape" -o "Crypt Escape.mio"
```

`make_art.py` in two of the folders draws the pictures and writes the rules again.
[docs/mio_build.md](../docs/mio_build.md) explains the format of the files and how
the games work.
