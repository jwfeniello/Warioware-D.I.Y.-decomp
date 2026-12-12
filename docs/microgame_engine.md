# Microgame engine (ITCM)

The microgame engine plays a microgame made in the editor: it moves the 15
objects, animates them, tests their rules every tick, runs the actions of the
rules that fire, and decides win or loss. Its hot code is copied to ITCM
(`0x01FF8000`) at boot, together with the canvas routines that read, write
and copy tiled pixel surfaces.

Types:

- [include/wwdiy/microgame.h](../include/wwdiy/microgame.h): the running
  microgame (`MicrogameRuntime`, `MicrogameObject`, decoded rules, `Display`)
  and the saved microgame data (`SavedRules`, `GAME_*` offsets).
- [include/wwdiy/canvas.h](../include/wwdiy/canvas.h): `CanvasSurface`, plain C
  types only, includable from any module.
- [include/wwdiy/microgame_engine.h](../include/wwdiy/microgame_engine.h):
  what the engine code adds on top: counts, time and space constants, the
  modes of every condition and action, the tempo timing block, the display
  slots the engine calls, and offset checks for every runtime
  field the code uses.

The names and fields below come from cleaning up the ITCM sources (batch 0).
Each one is backed by the routines named in the tables. Later batches
(main `0x02028000`-`0x02038000`, ov020) continue from here. *Probably* marks
an inference.

## Who runs it

During play, ov020's round scene holds the runtime at scene `+0xD640` and the
display (the object that draws, plays sounds and reports touches) at scene
`+0x3F824`. `LoadRoundSceneData` points `runtime->display` at it, sets `flipX`
and `untimed`, and calls `RestartMicrogameRuntime`. Each frame the scene's
`UpdateSceneSequence` checks the countdown cues and calls
`UpdateMicrogameInputAndSimulation`.

## Frame by frame

`UpdateMicrogameInputAndSimulation` (`01FFAE8C`), once per frame:

1. Return if `paused`.
2. `dt = tempo * 0x1000 / 120`: one tick per frame at tempo 120, in 20.12
   fixed point. After the result, `timeAfterResult` grows by `dt`.
3. If time is up (`IsMicrogameTimeUp`), only `time` moves on and the display
   gets `tick(0x1000)`.
4. If the stylus is down, the topmost object (in the game's object order)
   whose pixel under the stylus is solid (`TestObjectPixelAtPoint`) gets
   `tapped`; a touch inside the 192 x 128 play area sets `screenTouched`.
   Coordinates are mirrored when `flipX` / `flipY` are set.
5. `AdvanceMicrogameSimulation(runtime, dt)`.
6. Play the queued sounds (`Display::playSound(sound, x)`), oldest first once
   the 8-slot ring has wrapped, then empty the queue.

`AdvanceMicrogameSimulation` (`01FFB108`) adds `dt` to `tickRemainder` and
runs one whole tick (0x1000) at a time:

1. `wasFrozen = frozen`.
2. If time is up: just advance `time`.
3. `RunMicrogameObjectRules(runtime, first)`, where `first` is 1 only on the
   frame's first tick (touch conditions need it).
4. `beat` = the step of the current time; on the first tick `firstBeat` too.
5. `time += 0x1000`. If time is now up, `Display::timeout()`; otherwise, if
   the timing block reached a new step, `Display::update(step, tempo, flipX)`,
   which plays that step of the song (*probably* `PlayMicrogameMusicStep`).
6. Unless frozen: `UpdateMicrogameObjectAnimations`, then
   `UpdateAllMicrogameObjects` (motion: `func_01FFC2E4` then
   `ApplyMicrogameObjectVelocity` for every object).
7. Draw every object (`DrawMicrogameObjectFrame`) and `Display::tick`.
8. On the last tick: one more rule pass; if neither won nor lost, the
   microgame is lost; attached objects are moved and everything is redrawn.
9. `StepMicrogameSimulation(clock, 0x1000)` advances the tempo timing block;
   then `Display::won()` / `lost()` if the result came this tick.

## Time

Engine time is in ticks, 20.12 fixed point. The microgame clock counts
**steps** of 7.5 ticks, `_s32_div_f(time * 2, 15) / 0x1000`: a 16th note of
the song, 1/8 second at tempo 120. `beat`, `firstBeat`, time conditions and
the length table all count steps (the header keeps the existing field names
`beat` and `firstBeat`).

| Length (game byte `0xE605`) | Steps | Ends |
| --- | --- | --- |
| 0 short | 32 (`data_020b7d0c[0]`) | when the step counter reaches 32 |
| 1 long | 64 | at 64 |
| 2, or `runtime->untimed` | - | 8 steps after the result, on the next multiple of 32 steps |

`IsMicrogameEndDelayElapsed` is the same test two steps later. The countdown
cues `IsSequenceBeatMinus13/9/5` fire once the step counter leaves step
(length - 13), (length - 9) and (length - 5); ov020 shows "3", "2", "1" on
them.

Random-time conditions roll their step once at start
(`InitializeMicrogameObject`), capped like fixed times to 32 or 64 steps.

## Rule evaluation

`RunMicrogameObjectRules` (`01FFB374`), one rule pass:

1. For every active object and rules 1-5 (rule 0 is the start state),
   `CheckMicrogameRuleTriggers` samples whether the rule fires, before any
   action can change another object. The object's `hitFlags` are cleared.
2. Clear `wonThisTick`, `lostThisTick`, `screenTouched`; copy `switchOn` to
   `previousSwitch`; clear `tapped` (and the unknown byte `reserved2`).
3. Unless frozen, `ExecuteMicrogameRuleActions` for every rule that fired.
4. `EvaluateMicrogameWinConditions`, then draw every object.
5. Rebuild `ruleFlags`: bit j of `ruleFlags[i]` is set when i is j or hangs
   from j through attachments (`PropagateObjectRuleFlags`).
   `FindMicrogameObjectContact` uses it to skip an object's own attachments.

`CheckMicrogameRuleTriggers` first updates the rule's contacts
(`UpdateMicrogameRuleContacts`: `TestMicrogameObjectOverlap` or
`TestMicrogameObjectInRectangle`, then `UpdateRuleContactEdge` sets
`touching` and the one-tick `touchStarted`). A rule fires when every condition
up to the first empty one holds and there is at least one.

| Condition (`kind`) | `args[0]` | Holds when |
| --- | --- | --- |
| 1 touch | 0 object, 1 screen | `tapped` / `screenTouched`, on the frame's first tick only |
| 2 time | 0 at step `args[1]`, 1 random | the step counter reaches the step this tick (`beat` < step <= now) |
| 3 contact | 0 started, 1 touching | `touchStarted` / `touching`; `args[6]` 0 = object `args[1]` (a `hitFlags` bit also counts), 1 = rectangle `args[2..5]` |
| 4 switch | object (-1 none); `args[1]`: 0 turned on, 1 on, 2 turned off, 3 off | compares `switchOn` and `previousSwitch` |
| 5 animation | 0 art is `args[1]`, 1 animation ended | `art` / `animationEnded` |
| 6 outcome | 0 won now, 1 lost now, 2 won, 3 lost, 4 not won, 5 not lost | `wonThisTick`, `lostThisTick`, `won`, `lost` |

| Action (`kind`) | Mode | Effect (`ExecuteMicrogameRuleActions`, not yet byte-matched) |
| --- | --- | --- |
| 1 move | 0 travel, 1 stop, 2 place, 3 swap, 4 move in area, 5 follow | sets `motion`, targets and velocity; ignored when `motion` is 5 (locked) |
| 2 switch | 0 on, 1 off | `switchOn` |
| 3 lose | | `lost`, `lostThisTick` unless decided |
| 4 animation | 0 play (`args`: art, playback, rate), 1 stop | `art`, `playback`, `rate`, `frame` |
| 5 sound | bank | queues sound `mode * 8 + args[0]` (0-63) at the object's x |
| 6 effect | 0, 1; 2 once; 3 freeze | `Display::effect(mode, tempo)`; 3 also sets `frozen` |

Win conditions: the game is won once every condition of any of the 6 groups
holds (switch on or off of an object); an empty first slot disables a group.

## Motion and animation

Positions are 20.12 pixels in the 192 x 128 play area; whole pixels are
`(pos + 0x10000000) / 4096 - 65536` (rounding down). Relative positions are
stored around the centre (96, 64). `ApplyMicrogameObjectVelocity` clamps to
+-16384 pixels.

| `motion` | Meaning |
| --- | --- |
| 0 still | velocity 0 |
| 1 attached | follows `parent` at `offsetX/Y` (`UpdateAttachedObjectPositions`, recursive, with a visited list against loops) |
| 2 travelling | towards `targetX/Y`, stops on arrival |
| 3 wandering | inside the `movementArgs` area (`StartMicrogameBoundedMotion`: pattern 2 random direction, 3 left/right at half speed) |
| 4 following | towards another object plus offset |
| 5 locked | moves like travelling (`func_01FFC2E4`) but ignores move actions |

Speed setting 0-4 indexes `data_020b7d28`: 0.5, 1, 1.5, 3, 6 pixels per tick.

`UpdateMicrogameObjectAnimations`: frame = time played / time per frame,
where the time per frame comes from `data_020b7d3c` (60, 30, 15, 7.5, 3.75
ticks) by `rate`, or by the art's own rate when `rate` is -1. Playback 1
(once) stops on the last frame and, for two frames or more, sets
`animationEnded` for one tick and `animationFlag` for good; playback 2 loops.

Contact uses per-pixel masks: `BuildFrameContactMask` makes one 64 x 64 bit
mask per frame from the art's 4-bit tiles, `BuildAnimationContactMasks` ORs
the four frames into a fifth, and `FindAnimationContactBounds` measures its
empty margins, which keep objects inside areas
(`PlaceMicrogameObjectInRegion`, `StartMicrogameBoundedMotion`). Art is
(n + 1) x 16 pixels square, n from `GetObjectAnimationByte`.

## Start

- `ConstructMicrogameRuntime_01ff9bc0`: timing block (bpm 120), 15 objects,
  random generator; tempo 120, `beat` and `firstBeat` -1.
- `ResetMicrogameRuntime(runtime, seed)`: clears the per-play state, resets
  the objects, reseeds the generator.
- `RestartMicrogameRuntime`: clears the per-play state and result, copies
  `flipX/flipY` to the display (`+8`, `+9`) and calls display slot 4, then
  `DecodeMicrogameRulesAndInitializeObjects` and `RenderAllMicrogameObjects`.
- `InitializeMicrogameObject`: an object is active if it exists and rule 0 has
  actions. Action 0 of rule 0 is the start animation, action 1 the start
  position (a point, a random free spot with up to 24 tries, or attached).
  Then the random delays are rolled (six times over; the last roll is kept).

## MicrogameRuntime fields

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x00` | `game` | loaded microgame data |
| `0x04` | `display` | virtual calls throughout; ov020 points it at scene `+0x3F824` |
| `0x08`-`0x23` | tempo timing block (`MicrogameTiming`; the header names are `clock`, `displaySetting`, `sendUpdates`) | Built by `ConstructFadeState`, advanced by `StepMicrogameSimulation`. `+0x04` is game byte `0xB95A`, the song's first byte: when nonzero, `InitTempoTiming` alternates long and short steps (*probably* swing). `+0x0C` the step passed to `Display::update`, `+0x10` time into the step (0x7800 per step), `+0x18` (runtime `0x20`) step reached |
| `0x24` | `untimed` | `IsMicrogameTimeUp`; ov020 sets it for length 2 or a scene flag, and skips the countdown when set |
| `0x25` | `paused` | `UpdateMicrogameInputAndSimulation` returns at once. Set by `StartPlaybackVirtual` (then display slot 5) and `LoadRoundSceneData`, cleared by `StopPlaybackVirtual` (slot 6); *the two names look swapped* |
| `0x26` / `0x27` | `wasFrozen` / `frozen` | effect 3 |
| `0x28` | `screenTouched` | |
| `0x29` | `onceEffectPlayed` | effect 2 |
| `0x2C` / `0x30` / `0x34` | `time`, `timeAfterResult`, `tickRemainder` | 20.12 ticks |
| `0x38` | int, only cleared | constructor, reset, restart |
| `0x3C` | `tempo` | 120 by default |
| `0x40`-`0x43` | `won`, `lost`, `wonThisTick`, `lostThisTick` | |
| `0x44` / `0x45` | `flipX`, `flipY` | mirror the play area |
| `0x48` / `0x4C` | `beat`, `firstBeat` | steps; -1 before play |
| `0x50` | `objects[15]` | 0x2A14 bytes each |
| `0x2777C` | `ruleFlags[15]` | attachment groups (see above) |
| `0x2779C` | `random` | 64-bit LCG (`SeedMicrogameRandomState`) |
| `0x277C0` | `sounds` | count, 8 sound ids, 8 x positions |
| `0x27804` / `0x2BB84` / `0x320C4` | decoded conditions, actions, win conditions | `DecodeMicrogameRulesAndInitializeObjects` |

Size `0x321E4` (checked in the header).

## MicrogameObject fields

Layout in [microgame.h](../include/wwdiy/microgame.h); notes from this pass:

- `animationFlag` (`+0x05`) is the "end already reported" latch of a one-shot
  animation; `animationEnded` (`+0x06`) is the one-tick pulse.
- `reserved2` (`+0x02`) is cleared with `tapped` every rule pass; its use is
  unknown.
- `hitFlags` (`+0x28F0`): set by the motion code when objects bump (each gets
  the other's bit, *as far as the nonmatching source shows*), cleared before
  each rule pass, read by object contact conditions.
- `reserved2984` (`+0x2984`): a second 6 x 6 int table, initialised like
  `randomDelay` by `ResetMicrogameObjectState`; no matched code reads it.

Many matched routines reach object `i` at `(u8 *)runtime + i * 0x2A14` and add
`0x50` to every field offset; `&runtime->objects[i]` compiles differently, so
these sources use `MICROGAME_SHIFTED_BASE` / `MICROGAME_SHIFTED_OBJECT`.

## Display

`Display` slots named in microgame.h: 8 `tick`, 10 `drawObject` (art -1
hides), 12-14 touch, 15 `update` (music step), 16 `timeout`, 17 `playSound`,
18 `effect`, 19 `won`, 20 `lost`. Slots the engine also calls, by number
(`DISPLAY_SLOT_*`): 4 after a restart, 5 and 6 with `paused`, 9
(`CallChildVirtual24`), 11 set an object's draw layer
(`RenderAllMicrogameObjects`: layer 0 for all, then 1, 2, ... in object
order). The display object keeps copies of `flipX` / `flipY` at `+8` / `+9`.

## Canvas surfaces

`CanvasSurface` (the `ImageBuffer` class, 0x28 bytes) is a tiled pixel buffer:

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x00` | vtable | `ConstructImageBuffer` |
| `0x04` | pixels | allocated by `InitCanvasSurface` |
| `0x08` | size in bytes | tiles x 32 (4-bit) or x 64 (8-bit) |
| `0x0C` / `0x10` | width / height in tiles | `InitCanvasSurface`; `LoadCanvasCharFile*` from the NCGR |
| `0x14` | format: 0 = 4-bit, 1 = 8-bit | NCGR pixel format 3 -> 0, 4 -> 1 |
| `0x18`-`0x24` | clip left, right, top, bottom (pixels, right/bottom exclusive) | `SetCanvasPixel` ignores, `GetCanvasPixel` reads 0 outside |

The VRAM copies take `GetGraphicsTileBase` target flags (bit 4 main engine,
bit 5 sub engine, bits 2-3 BG/OBJ, bits 0-1 BG number) and copy once per
engine bit. `Read/WritePackedTileRegion` convert the clip rectangle to and
from 4-bit tile data; an 8-bit surface stores one 4-bit value per byte.

## Tables in the main binary

| Address | Contents | Used by |
| --- | --- | --- |
| `020B7D0C` | steps per length: 32, 64 | time-up and countdown checks |
| `020B7D28` | speeds: 0x800, 0x1000, 0x1800, 0x3000, 0x6000 (20.12 px/tick) | motion |
| `020B7D3C` | time per frame: 0x3C000, 0x1E000, 0xF000, 0x7800, 0x3C00 | animation |
| `020BA9C0` | NitroSDK sine/cosine table | motion |

## Other ITCM code

`01FFDEDC` and `01FFDF44` are the NitroSDK `OS_IrqHandler` and
`OS_IrqHandler_ThreadSwitch` (assembly, matching `os_irqHandler.c`);
`01FFE0C0`-`01FFE194` are SDK DMA routines.

## Open questions

- What effects 0 and 1 show, and what display slots 4, 5, 6 and 9 do.
- The byte at object `+0x02` and the int at runtime `+0x38`.
- `GAME_TIMER_SETTING` (`0xB95A`) is the first byte of the saved song, not a
  timer; it is *probably* the swing setting.
