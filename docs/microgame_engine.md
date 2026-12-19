# Microgame engine (ITCM, main, ov020)

The microgame engine plays a microgame made in the editor: it moves the 15
objects, animates them, tests their rules every tick, runs the actions of the
rules that fire, and decides win or loss. Its hot code is copied to ITCM
(`0x01FF8000`) at boot, together with the canvas routines that read, write
and copy tiled pixel surfaces. The main binary holds the rest: the display
that draws a running microgame and plays its song, the saved microgame and
save data code, the tutorial scripts and the scene base class every screen
derives from. ov020 is the screen that plays microgames one after another.

This document covers ITCM, main `0x02028000`-`0x02038000` and ov020. Names in
backticks are the current symbol names; better names proposed for many of
them are in the renames file and not applied yet. *Probably* marks an
inference.

Types:

- [include/wwdiy/microgame.h](../include/wwdiy/microgame.h): the running
  microgame (`MicrogameRuntime`, `MicrogameObject`, decoded rules, `Display`)
  and the saved microgame data (`SavedRules`, `SavedObject`, `SavedArt`,
  `GAME_*` offsets, `RULE_*` and `START_*` bit fields).
- [include/wwdiy/microgame_engine.h](../include/wwdiy/microgame_engine.h):
  what the engine code adds on top: counts, time and space constants, the
  modes of every condition and action, the tempo timing block, the display
  slots the engine calls, the main display (`MicrogameDisplay`,
  `DisplaySprite`), the tutorial scripts, and offset checks for every
  runtime field the code uses.
- [include/wwdiy/microgame_play.h](../include/wwdiy/microgame_play.h): the
  ov020 play scene (`MicrogamePlay` fields, `MicrogamePlayScene` virtual
  slots), its round list, step table, session globals and timing constants.
- [include/wwdiy/scene.h](../include/wwdiy/scene.h): the scene base
  (`SceneBase`) with its prompt window and message bar, the control classes
  it is built of, the scene callback type, and the display globals
  (`gScreens`, `gPalettes`, `gBgLayers`, `gFont`).
- [include/wwdiy/save.h](../include/wwdiy/save.h): the save record, the
  creation header and the save manager.
- [include/wwdiy/canvas.h](../include/wwdiy/canvas.h): `CanvasSurface`, plain C
  types only, includable from any module.

Every header checks the offset of each named field at compile time, so a
wrong pad size fails to build instead of shifting the fields after it.

## How a microgame runs

During play, ov020's scene holds the runtime at scene `+0xD640` and the
display (the object that draws, plays sounds and reports touches) at scene
`+0x3F824`. `LoadPlayRoundGame` points `runtime->display` at it, sets `flipX`
and `untimed`, and calls `RestartMicrogameRuntime`. Each frame the scene's
`StepPlayMicrogame` checks the countdown cues and calls
`UpdateMicrogameInputAndSimulation`. The editor (ov019) builds two displays
of its own (see "The main display").

### Start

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

### Frame by frame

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
   which plays that step of the song (`PlayMicrogameMusicStep`).
6. Unless frozen: `UpdateMicrogameObjectAnimations`, then
   `UpdateAllMicrogameObjects` (motion: `func_01FFC2E4` then
   `ApplyMicrogameObjectVelocity` for every object).
7. Draw every object (`DrawMicrogameObjectFrame`) and `Display::tick`.
8. On the last tick: one more rule pass; if neither won nor lost, the
   microgame is lost; attached objects are moved and everything is redrawn.
9. `AdvanceTempoTiming(clock, 0x1000)` advances the tempo timing block;
   then `Display::won()` / `lost()` if the result came this tick.

## Runtime and object layout

### MicrogameRuntime

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x00` | `game` | loaded microgame data |
| `0x04` | `display` | virtual calls throughout; ov020 points it at scene `+0x3F824` |
| `0x08`-`0x23` | tempo timing block (`MicrogameTiming`; the header names are `clock`, `displaySetting`, `sendUpdates`) | see "Timing and length" |
| `0x24` | `untimed` | `IsMicrogameTimeUp`; ov020 sets it for length 2 or a boss game, and skips the countdown when set |
| `0x25` | `paused` | `UpdateMicrogameInputAndSimulation` returns at once. Set by `PauseMicrogame` (then display slot 5) and `LoadPlayRoundGame`, cleared by `ResumeMicrogame` (slot 6); *the two names look swapped* |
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
| `0x2777C` | `ruleFlags[15]` | attachment groups (see "Rule evaluation") |
| `0x2779C` | `random` | 64-bit LCG (`SeedMicrogameRandomState`) |
| `0x277C0` | `sounds` | count, 8 sound ids, 8 x positions |
| `0x27804` / `0x2BB84` / `0x320C4` | decoded conditions, actions, win conditions | `DecodeMicrogameRulesAndInitializeObjects` |

Size `0x321E4` (checked in the header).

### MicrogameObject

The layout is in [microgame.h](../include/wwdiy/microgame.h). Notes:

- `animationFlag` (`+0x05`) is the "end already reported" latch of a one-shot
  animation; `animationEnded` (`+0x06`) is the one-tick pulse.
- `reserved2` (`+0x02`) is cleared with `tapped` every rule pass; its use is
  unknown.
- `hitFlags` (`+0x28F0`): set by the motion code when objects bump (each gets
  the other's bit, *as far as the nonmatching source shows*), cleared before
  each rule pass, read by object contact conditions.
- `reserved2984` (`+0x2984`): a second 6 x 6 int table, initialised like
  `randomDelay` by `ResetMicrogameObjectState`; no matched code reads it.

### Motion

Positions are 20.12 pixels in the 192 x 128 play area; whole pixels are
`(pos + 0x10000000) / 4096 - 65536` (rounding down). Relative positions are
stored around the centre (96, 64). `ApplyMicrogameObjectVelocity` clamps to
+-16384 pixels.

| `motion` | Meaning |
| --- | --- |
| 0 still | velocity 0 |
| 1 attached | follows `parent` at `offsetX/Y` (`UpdateAttachedObjectPositions`, recursive, with a visited list against loops) |
| 2 travelling | towards `targetX/Y`, stops on arrival |
| 3 wandering | roams the `movementArgs` area in one of four styles (`enum RoamStyle`, below) |
| 4 following | towards another object plus offset |
| 5 locked | moves like travelling (`UpdateMicrogameObjectMotion`) but ignores move actions |

Speed setting 0-4 indexes `gMicrogameSpeeds`: 0.5, 1, 1.5, 3, 6 pixels per tick.
`ComputeObjectVectorLength` uses the hardware square root unit.

Roaming (`UpdateMicrogameObjectMotion`), by the editor's names: *Wiggle* (0)
turns at random every tick, up to 90 degrees at 1 pixel a tick; *Insect* (1)
does the same up to 17 degrees (`gRoamTurnRange`); outside the area both turn
halfway towards a random spot in it. *Reflect* (2) goes straight and reflects
off the area's edges. *Bounce* (3) falls with a gravity of speed / 16 and
jumps off the bottom just high enough to reach the top. With "Try not to
overlap" (`MOVE_AVOID_OVERLAP`) an object also turns away from the objects it
touches.

### Animation and contact

`UpdateMicrogameObjectAnimations`: frame = time played / time per frame,
where the time per frame comes from `gAnimationFrameTimes` (60, 30, 15, 7.5, 3.75
ticks) by `rate`, or by the art's own rate when `rate` is -1. Playback 1
(once) stops on the last frame and, for two frames or more, sets
`animationEnded` for one tick and `animationFlag` for good; playback 2 loops.

Contact uses per-pixel masks: `BuildFrameContactMask` makes one 64 x 64 bit
mask per frame from the art's 4-bit tiles, `BuildAnimationContactMasks` ORs
the four frames into a fifth, and `FindAnimationContactBounds` measures its
empty margins, which keep objects inside areas
(`PlaceMicrogameObjectInRegion`, `StartMicrogameBoundedMotion`). Art is
(n + 1) x 16 pixels square, n from `GetObjectSize`.

## Rules

### Rule evaluation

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

### Conditions and actions

| Condition (`kind`) | `args[0]` | Holds when |
| --- | --- | --- |
| 1 touch | 0 object, 1 screen | `tapped` / `screenTouched`, on the frame's first tick only |
| 2 time | 0 at step `args[1]`, 1 random | the step counter reaches the step this tick (`beat` < step <= now) |
| 3 contact | 0 started, 1 touching | `touchStarted` / `touching`; `args[6]` 0 = object `args[1]` (a `hitFlags` bit also counts), 1 = rectangle `args[2..5]` |
| 4 switch | object (-1 none); `args[1]`: 0 turned on, 1 on, 2 turned off, 3 off | compares `switchOn` and `previousSwitch` |
| 5 animation | 0 art is `args[1]`, 1 animation ended | `art` / `animationEnded` |
| 6 outcome | 0 won now, 1 lost now, 2 won, 3 lost, 4 not won, 5 not lost | `wonThisTick`, `lostThisTick`, `won`, `lost` |
| 7 blank | - | `CONDITION_BLANK`: `GetRuleDescriptionMessage` shows " "; the decoder clamps kinds to 0-6, so it would run as an outcome condition |

Random-time conditions roll their step once at start
(`InitializeMicrogameObject`), capped like fixed times to 32 or 64 steps.

| Action (`kind`) | Mode | Effect (`ExecuteMicrogameRuleActions`, not yet byte-matched) |
| --- | --- | --- |
| 1 move | 0 travel, 1 stop, 2 place, 3 swap, 4 move in area, 5 follow | sets `motion`, targets and velocity; ignored when `motion` is 5 (locked) |
| 2 switch | 0 on, 1 off | `switchOn` |
| 3 lose | | `lost`, `lostThisTick` unless decided |
| 4 animation | 0 play (`args`: art, playback, rate), 1 stop | `art`, `playback`, `rate`, `frame` |
| 5 sound | category | queues sound `mode * 8 + args[0]` (0-63, `enum MicrogameSound`) at the object's x |
| 6 effect | 0 flash, 1 shake, 2 confetti (once), 3 freeze (`enum EffectMode`) | `Display::effect(mode, tempo)`; 3 also sets `frozen` |
| 7 start position | | only rule 0 action 1 (`ACTION_START_POSITION`) |

### Win conditions

The game is won once every condition of any of the 6 groups holds (switch on
or off of an object); an empty first slot disables a group, so a game without
win conditions cannot be won. Win kind 3 (`WIN_UNSET`) is a condition still
being made in ov019: the object is chosen but not the test ("When <object>
switch ...", message 0x14018B). `EvaluateMicrogameWinConditions` ignores it.

### Saved rule bit fields

The saved rules (`SavedRules`, game `+0xBB89`) are packed bit fields,
written by `WriteRuleBits` and read by `ReadRuleBits` / `ReadSignedRuleBits`.
The wording the editor shows for each of them is bank 0x14 (`python
scripts/messages.py bank 0x14`), and `scripts/mio_dump.py` prints a game's
rules in it. Every condition, action and win condition keeps its kind in bits 0-3
(`RULE_KIND_BIT`). Positions as in `DecodeMicrogameRulesAndInitializeObjects`:

| Entry | Bits | Field |
| --- | --- | --- |
| condition 2 (time) | 4-11, 12-19 signed, 20-27 signed | mode (`TimeTest`), step (or low end), high end. `HasExtendedRuleTime` looks for steps >= 32 |
| condition 3 (contact) | 6-9, 50-51 | other object, shape (`ContactShape`, `CONTACT_CONDITION_SHAPE_*`; `GetRuleDescriptionMessage`) |
| condition 4 (switch) | 12-15, 16-23 | object tested, test (`SWITCH_CONDITION_*`; ov019 `StartEditorSwitchPreview`); `CopyMicrogameObjectRules` points the object at the copy when it names the source |
| condition 5 (animation) | 4-11, 12-19 | mode (`AnimationTest`), art |
| any condition | 52-53 | lesson state (below) |
| action 1 (move) | 4-7 | `MoveMode` (`ACTION_MOVE_MODE_*`; `DrawMoveModeIconSprite` shows icon 23 + mode of editor image 2); travel: 8-9 1 jumps to a start first, 10-11 1 takes it from object 12-15, start x 16-25 and y 26-35, 36-37 target (0 direction, 1 random direction, 2 point), point 38-47 and 48-57, direction 58-61 (0 north, clockwise), speed 62-64; place: 8-11 1 attaches to object 18-21, else 12-14 1 is a random spot (15-17 1 avoids other objects) of the area, x and y 22-31 and 32-41, far corner 42-51 and 52-61; swap: object 8-11; roam: style 8-11, 12-14 1 avoids other objects, area 15-54, speed 55-57; follow: object 8-11, offset 12-21 and 22-31, speed 32-41 |
| action 4 (animation) | 4-11, 12-19, 20-27, 28-35 | mode (0 play), art, playback, rate. Rule 0 action 0 is this action: the start animation (`START_ART_BIT` ...) |
| action 7 (start position) | 4-6, 7-9, 10-12, 13-16, 17-26, 27-36 | placement (1 attached), position kind, random style, parent, x, y (signed, `START_*`); read by `IsObjectFollowChainClear` (ov019 `0x02206288`) too |
| any action | 68-69 | lesson state |
| win condition (1 byte) | 4-7 | object |

**Lesson state** (`RULE_LOCK_*`): 0 for an ordinary entry. A lesson template
sets 1, which disables the entry (the decoder ends the condition list
there and skips the action in rules 1-5); ov019's `OpenEditorModePanel`
rewrites 1 to 2 when the player makes the item. `RemoveRuleCondition` and
`RemoveRuleAction` never delete an entry whose state is nonzero: they set
it to 1. `RuleHasLessonEntries` reports whether a rule has such an entry.

Rule routines of the main binary: `CountRuleActions` (actions of a
rule; on rule 0 it tells whether the object exists), `CountWinConditions`
and `ShiftOutWinCondition` (count and remove win conditions of a group),
`ClearWinConditionGroup` (empty a win-condition group), `IsObjectInWinConditions` (an
object named by a win condition), `IsMicrogameObjectReferenced` (another
object's rules name an object), `ObjectRulesUseArt` (an object's
rules name one of its arts), `CopyRuleEntries`, `CopyMicrogameObjectRules`,
`CopyObjectRuleAction`, `StoreObjectRule` (stores a rule),
`ClearObjectRule`, `HasAnyMicrogameObject`.

## Timing and length

Engine time is in ticks, 20.12 fixed point. The microgame clock counts
**steps** of 7.5 ticks, `_s32_div_f(time * 2, 15) / 0x1000`: a 16th note of
the song, 1/8 second at tempo 120. `beat`, `firstBeat`, time conditions and
the length table all count steps (the header keeps the existing field names
`beat` and `firstBeat`).

| Length (game byte `0xE605`) | Steps | Ends |
| --- | --- | --- |
| 0 short | 32 (`gMicrogameLengthSteps[0]`) | when the step counter reaches 32 |
| 1 long | 64 | at 64 |
| 2, or `runtime->untimed` | - | 8 steps after the result, on the next multiple of 32 steps |

`IsMicrogameEndDelayElapsed` is the same test two steps later. The countdown
cues `IsMicrogameCountdown3Due/9/5` fire once the step counter leaves step
(length - 13), (length - 9) and (length - 5); ov020 shows "3", "2", "1" on
them.

**The tempo timing block** (`MicrogameTiming`, runtime `0x08`-`0x23`; the same
layout as `MusicTiming` of the music editor): `ConstructTempoTiming` builds it
with bpm 120, `InitTempoTiming` starts it at a step, `AdvanceTempoTiming`
advances it by one tick at the end of every tick. `+0x04` is game byte
`0xB95A`, the song's first byte (`GAME_TIMER_SETTING`): when nonzero,
`InitTempoTiming` alternates long and short steps (*probably* swing; even
steps 0xA000, odd ones 0x5000, `TIMING_SWING_*`). `+0x0C` is the step passed
to `Display::update`, `+0x10` the time into the step (0x7800 per step),
`+0x18` (runtime `0x20`) is set when a step is reached.
`SeekTempoTiming` moves such a block by a signed time, stepping
backward over step boundaries too.

The tempo also speeds up the song and the play scene; see "The music
player" and "Time and speed" in the play scene.

## Display and effects

### The Display interface

`Display` slots named in microgame.h: 8 `tick`, 10 `drawObject` (art -1
hides), 12-14 touch, 15 `update` (music step), 16 `timeout`, 17 `playSound`,
18 `effect`, 19 `won`, 20 `lost`. Slots the engine also calls, by number
(`DISPLAY_SLOT_*`): 4 after a restart, 5 and 6 with `paused`, 9
(`CallChildVirtual24`), 11 set an object's draw layer
(`RenderAllMicrogameObjects`: layer 0 for all, then 1, 2, ... in object
order). The display object keeps copies of `flipX` / `flipY` at `+8` / `+9`.
Slot 7 is `slot7` in microgame.h because player/host.cpp defines
`Display::slot7`.

### The main display

`MicrogameDisplay` (0x1188 bytes, vtable `data_020C0EA0`) is the display of
the main binary: ov020 keeps it at scene `+0x3F824` for the runtime; ov019
builds two (`SetMicrogameDisplayGame` with VRAM target `0x18`, main OBJ, and
`0x28`, sub OBJ). It draws each object as a sprite of its own and the
background as a BG. Its vtable fills the `Display` slots:

| Slot | Routine | Does |
| --- | --- | --- |
| 0, 1 | `DestructMicrogameDisplay`, `DeleteMicrogameDisplay` | destructor, deleting destructor |
| 2 | `InitMicrogameDisplay` | numbers the sprites, loads `Menu/Misc` `BNorm.NCLR` and `BNega.NCLR`, makes the 24 x 16-tile background canvas and its BG, allocates the 0x8000-byte object tile buffer |
| 3 | `ResetMicrogameDisplay` | ends every effect (`StopMicrogameDisplayEffects`) |
| 4 | `AnimateSceneChildSprites` (not matched) | ends the effects, then sends the particles from the top of the screen to the bottom (bottom to top with `flipY`) at random x |
| 5, 6 | `ResetMicrogameObjectTimers`, `ShowControlIfPresent` | pause and resume: hide or show the particles (5 also clears the shake) |
| 7 | `SetMicrogameDisplayTempo` | the particle step = value * 0x1000 / 120: *probably* the tempo; no caller found |
| 8 | `UpdateSceneFlashAndShake` | `tick`: runs the flash and the shake |
| 9 | `DrawMicrogameDisplayBackground` | draws the background BG, mirrored by `flipX` / `flipY` |
| 10 | `DrawMicrogameDisplayObject` | `drawObject`: the sprite's object, art, frame, position + 32, switch, flips |
| 11 | `SetMicrogameDisplayLayer` | the sprite's OAM draw order |
| 12-14 | `IsTouchInPlayArea`, `GetMicrogameTouchX`, `GetMicrogameTouchY` | the touch inside (32-223, 32-159), and its position minus 32 |
| 15 | `PlayMicrogameMusicStep` | `update`: plays a step of the song |
| 16 | `StopMicrogameDisplaySounds` | `timeout`: stops players 11-15 and 7 with a 30-frame fade |
| 17 | `PlayMicrogameSound` | `playSound`: sequence `sound` of archive 7 on player 7, pan (x + 32) / 2 - 64 |
| 18 | `StartMicrogameSceneEffect` | `effect` (below) |
| 19, 20 | `PlayMicrogameWonSound` / `1182` | `won` / `lost`: sound 0xBC / 0xBD on the result handle |

The play area is drawn at (32, 32) on the screen.

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x0004` | `game` | `SetMicrogameDisplayGame`; every routine returns early without it |
| `0x0008` / `0x0009` | `flipX`, `flipY` | `RestartMicrogameRuntime` (`DisplayFields`), copied to every sprite by slot 10 |
| `0x000C` | `target` | VRAM target flags of the sprites (`DISPLAY_TARGET_MAIN` / `_SUB`) |
| `0x0010` / `0x0014` | `bgPalette`, `objPalette` | palette rows of the background and the sprites (`LoadMicrogameDisplayPalettes`) |
| `0x0018` | `sprites[15]` | `DisplaySprite`, 0x118 bytes each |
| `0x1080` / `0x108C` | `normalPalette`, `negativePalette` | `BNorm.NCLR`, `BNega.NCLR` |
| `0x1098`-`0x10D7` | sound handles | four note players (11-14), the drum player (15), `0x10C0` (*unknown use*), the sound player (7), the result sounds |
| `0x10D8` / `0x10DC` | `flashTime`, `shakeTime` | effects 0 and 1 |
| `0x10E0` | `particles` | a widget list; effect 2 |
| `0x10E4` | `frozen` | effect 3 |
| `0x10EC` | `background` | a `CanvasSurface` at the start of a larger image object, filled from `GAME_BACKGROUND` (`WriteTileRegionIfLoaded`) |
| `0x116C` | `backgroundLayer` | the BG that shows it |
| `0x1178` | `objectTiles` | 0x8000 bytes, the art blocks in OBJ tile order, sent to OBJ VRAM `0x18000` (`0x020343AC`) |
| `0x117C` | `extraOams` | added per object by `CountMicrogameObjectOams`; 0 at construction (*meaning unsure*) |
| `0x1180` / `0x1182` | `wonSound`, `lostSound` | 0xBC, 0xBD |
| `0x1184` | `musicOn` | `PlayMicrogameMusicStep` |

`DisplaySprite` (the widget base up to `0xC8`, then): `game` `0xC8`, `shown`
`0xCC`, `target` `0xD0`, OAM `priority` / `firstTile` (768) / `palette`
`0xD4`-`0xD8`, `object` / `art` / `frame` `0xE0`-`0xE8`, `rate` `0xF4` and
`elapsed` `0xF8` (`HasObjectAnimationPlayedOnce`: one frame counts as played
after 60 ticks), offsets `0xFC`, `switchOn` / `flipX` / `flipY`
`0x101`-`0x103`, two attached widgets `0x104` (kept at the art's top-right
corner, animation id + `switchOn`) and `0x108` (at the centre), the
frame's art block and its pixels `0x10C` / `0x110`, the art size `0x114`.
From the widget base: `drawX`/`drawY` `0x10`, `x`/`y` `0x14` (play position
+ 32), `drawOrder` `0x18`, flags `0x20` (bit 3 visible), `shakeX` `0x38`,
`flags40` (bit 0 needed to draw), `id` `0xBC`.

**Drawing.** OAM tiles are counted in 0x80-byte units at `0x18000`, so art
block b is OBJ tile 768 + b. Art sizes 0, 1 and 3 are one OBJ of 16, 32 or
64 pixels. A 48 x 48 art has no OBJ shape: `BuildObjectAnimationTiles`
rearranges each frame's 6 x 6 tiles into a 32x32, a 16x32, a 32x16 and a
16x16 part (tile offsets 0, 4, 6, 8) and `BuildObjectSpriteAttributes`
draws them as four OBJs, placed so the picture survives mirroring.
`IsSpritePixelOpaque` reads a pixel of the current frame. At most 96 OAM
entries less those the objects use go to the particles.

### Effects

`StartMicrogameSceneEffect`, `UpdateSceneFlashAndShake` and
`LoadMicrogameDisplayPalettes`; none run once frozen.

| Effect | Does |
| --- | --- |
| 0 | flash, 16 ticks: the BG palette row is `BNorm` lightened by \|ticks left * 4 - 32\| (the most at the start and the end) and copied to the OBJ row |
| 1 | shake, 30 ticks: BG0 and BG3 of the main screen move +-2 pixels on x, switching every 4 ticks, the sprites the other way |
| 2 | the particles appear and move at the tempo (*probably* confetti); played once per microgame |
| 3 | freeze: the particles stop and both palette rows become `BNega` (negative colours); the runtime's rules and motion stop |

### Canvas surfaces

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
`DrawGlyphWithDefault` (proposed `CopyCanvasToVram`) copies a whole surface.

## The music player

`PlayMicrogameMusicStep(display, step, tempo, mirror)` plays step `step % 32`
of pattern 0 of the game's song (`GetMicrogameMusicCell_*`;
`GetGameSongVolume/1/2` = volume, pan and instrument of pattern 0). Only
while `musicOn`, a game is loaded and sound is on (byte `0xD0` of
`data_0219F010`). For each melodic note: player 11 + track, sequence archive
instrument / 8, sequence (instrument % 8) * 25 + note. For each drum hit:
player 15, archive 6, sequence kit * 14 + drum. Volume from
`data_020B7D50` (0, 32, 64, 96, 127), pan from `data_020B7D58` (-64 ... 64;
4 - pan when `mirror`, the runtime's `flipX`), tempo ratio tempo * 256 /
120, pitch +6 semitones per 120 bpm, rounded down to whole semitones (64
units).

The song is a `MusicSong` cut to two patterns at game `+0xB95A` (see "Saved
microgame"); `InitGameSongPatterns` clears both.

## The scene base

`ConstructSceneBaseControls` (`0x02035084`) builds the part every screen's
scene object starts with (`SceneBase` in
[scene.h](../include/wwdiy/scene.h), 0x24C8 bytes); the scene constructors
of ov002, ov005, ov007, ov011, ov012, ov016-ov018, ov020 and ov027 call it
first, and `MicrogamePlay`'s own members start where it ends. It is a C++
class with a stream base, a second base at `+0x38` (the scene's control, a
widget list, vtable `data_020C19F8`) and a virtual base after the object's
end (vtable `data_020C1A68` for a plain `SceneBase`). `receiver` (`+0x154`)
points at the control; every scene callback runs on it.

`DeleteSceneBase` and `DestructSceneBase` are
its deleting and base-object destructors; `DestroySceneWidgetResources`
frees what it loaded.

### Callbacks

A scene callback (`SceneCallback`; `PlayCallback` in ov020) is an ARM C++
ABI pointer to a member function, `{function, 2 * this adjustment}`. The
main binary's table `data_020C1478` (proposed `gSceneSteps`, 53 entries,
`enum SceneStep`) holds the scene base's own routines with adjustment 0; a
stored copy has the adjustment lowered by 0x70 = 2 * 0x38, which turns
`this` from the control back into the scene. `data_020BFC00` (both words
0) is the empty callback.

### Fields

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x0010` | `manager` | *probably* the scene manager (`SetSceneDirtyFlag` in ov019 and ov020) |
| `0x0038` | `control` | `SceneList` (0xD8); flags at `+0x58` (ov020's `controlFlags`) |
| `0x0110` | `sprites` | heap blocks and results of `LoadAndRegisterPaletteFile` / `LoadAndRegisterTextureFile`: the prompt buttons' sprites |
| `0x0120` | `sounds[2]` | sound handles; [0] plays the prompt sounds |
| `0x0130`-`0x0136` | `promptX`, `promptY`, `promptWidth`, `promptHeight` | the window in tiles (`SetCircleWindow`, `DrawTiledWindow`) |
| `0x0138`-`0x013E` | `textX`, `textY`, `textWidth`, `textHeight` | the text area (`NNS_G2dMapScrToCharText`) |
| `0x0140` | `promptTiles` | the tilemap the window's border and inside are copied from (`DrawTiledWindow`'s source) |
| `0x0144` | `promptMessage` | drawn when nonzero (`ConfigurePromptWindow_*`) |
| `0x0148` | `textFirstTile` | the BG1 character the text starts at |
| `0x014C` | `textTop` | `DrawPromptWindowText` draws at y `textTop + 1` |
| `0x0150` | `promptControl` | an extra control shown with the window, hidden when a button is chosen |
| `0x0154` | `receiver` | the constructor: `&control` |
| `0x0158`-`0x018F` | `onClose`, `onFirst`, `onSecond`, `onThird`, `onOpen`, `confirmFirst`, `confirmOther` | the prompt callbacks (below); the constructor clears `0x0160`-`0x018F` only |
| `0x0190` | `textBackground` | the colour `DrawPromptWindowText` clears the text area to |
| `0x0194` / `0x0196` | `openSound` (11), `closeSound` (12) | played on opening and when a button is chosen |
| `0x019C` | `promptList` | `SceneList`: its `timer` counts the frames of the opening and closing, its `step` runs them; `flag21` set |
| `0x0274` | `promptButtons[7]` | `SceneSprite` (0x170) each, enum `ScenePromptButton` |
| `0x0C84` | `widgets[3]` | 0xC8-byte widgets; [0]'s step scrolls a BG, [2] animates the message bar |
| `0x0EDC` | `panel` | `ConstructPanel` |
| `0x22E0` | `paletteCycleTime` | `UpdatePromptPaletteCycle` (below) |
| `0x22E4` | `helpText` | the sub screen's scrolling help text (`SceneHelpText`: text pointer `+0x40`, changed flag `+0x50`); `InitAudioStreamFields`, `ResetScrollState`, `SetModeIfChanged` (menus ov002, ov008, ov012-ov015) |
| `0x233C` | `barImages[2]` | the message bar's 27 x 3-tile canvases |
| `0x238C` | `barTilemap` | the bar's frames (`LoadScreenTilemap`) |
| `0x23A0` / `0x23B8` | `barCanvas`, `barTextCanvas` | NitroSystem character and text canvases |
| `0x23C8`-`0x23D8` | `barMessage`, `barShownMessage`, `barDefaultMessage`, `barPendingMessage`, `barText` | text pointers: `SetWidgetValueAndAnimate`, `UpdateMessageBar`, `DrawMessageBarText`; `DrawNextMessageGlyph` draws `barMessage` one character a call and steps it |
| `0x23DC` / `0x23E0` / `0x23E4` | `barPenX`, `barPenY`, `barColor` | the pen of `DrawNextMessageGlyph` (reset to 2, 1; a newline: x 2, y + 11) and the text colour (2 after a reset, colour tags change it) |
| `0x23E5` | `barAlternate` | 1 at construction; with the default message shown, the bar uses its alternate frame |
| `0x23E8` | `messageWindow` | `InitMessageWindow` |
| `0x24C0` | `unknown24C0` | ov019's `MicrogameEditor.idleTimer` |

### The prompt window

A window on main BG1 (`gMainBg1`, `data_021A0AE4`) with a message and up to
three buttons. `ConfigurePromptWindow_*` (main `0x0203812C`-`0x020386EC`,
outside this module) store the callbacks and `promptControl`, draw the
message into BG1 characters (`DrawPromptWindowText`), play `openSound` and
start an opening step. Every step routine runs as `promptList.step`:

| Window | Buttons | Opening | Chosen | Closing, then |
| --- | --- | --- | --- | --- |
| pair | 0 and 1 | `OpenPromptPairWindow` | `ChoosePromptPairFirst` (first: `confirmFirst`, sound 8) / `_02035f44` (second: `confirmOther`, sound 6) | `ClosePromptPairFirst` -> `onFirst` / `_020364a8` -> `onSecond` |
| choice | 2 and 3, or 2, 3 and 4 | `OpenPromptChoice2Window` / `_020366d8` | `PressPromptChoiceFirst/148/140` lock the buttons; the next frame `ConfirmPromptChoiceFirst/118/128` call `confirmFirst` / `confirmOther` and stay open on 0 | `ClosePromptChoiceFirst` -> `onFirst`, `_02036af0` -> `onSecond`, `_02036c98` -> `onThird` |
| single | 5 or 6 | `OpenPromptSingleWindowA` / `_02036f60` | `ChoosePromptSingle` (`confirmFirst`, sound 7) | `ClosePromptSingle` -> `onClose` |
| plain | none | `OpenPromptPlainWindow` | - | - |

Opening: `SetCircleWindow` draws the window at (frames so far) steps and
returns nonzero once it is full; then `onOpen` runs, the text is mapped
into the window (palette 13), `promptControl` is shown and the buttons are
placed 20 pixels above the window's bottom edge (a three-button window
puts buttons 2 and 3 40 above it and button 4 one row lower). Choosing a
button hides the buttons and `promptControl`, redraws the bare window and
plays sound 8, 6 or 7, then `closeSound`. Closing shrinks the window to
nothing (max(width, height) / 2 steps), hides `promptList` and calls the
chosen button's callback. `ClosePromptSingleAlt` is a copy of the
single-button close (table entry 7, `SCENE_STEP_CLOSE_SINGLE_ALT`;
`HideTransferPromptControls`, `0x020387D4`, starts it). Which button pressed
calls which handler is set by the button descriptions
(`data_020C173C` ...), *probably* through their press handlers.

### The message bar

Rows 20-23 of the sub screen (`InitializePromptTextLayers`, `0x02038E58`):
sub BG2 shows `barImages[0]` as 27 x 3 tiles at (4, 21) inside a frame
from `barTilemap` (rows 0-3, or 4-7 for the alternate frame); sub BG1 shows
`barImages[1]` from rows 8-11. `UpdateMessageBar` (table entry 2) shows
`barPendingMessage` through `SetWidgetValueAndAnimate` and redraws the
bar; `DrawMessageBarText` (entry 13, the `+0xA4` callback of `widgets[2]`)
draws `barText` into `barImages[1]` and sends it to sub BG1.
`UpdatePromptPaletteCycle` cycles colour 8 of BG palette row 13 (the
prompt and bar palette) through the three colours of `data_020B7EF0`, one
per 4 ticks, on the screens its flags name.

### Other routines

`InitializeScenePromptControls` frees what was loaded, resets both screens'
settings (keeping their `busy` words), loads the prompt's characters,
the bar tilemap and the button sprites, and sets up the seven buttons
(hidden, OAM priority 3 except button 4). `LoadSceneExtendedPalettes` builds
the extended palettes: main BG slot 3 gets rows 1-15 made from row 0, colour
i of row j being 5/8 colour i + 3/8 colour j (colour 0 counts as grey); the
sub BG and sub OBJ extended palettes repeat row 0. `DrawSpriteText_*` draw
text into a 0x170-byte sprite widget's OBJ characters (main or sub OBJ VRAM
by the widget's `target`); `DrawNumberAlt` draws a number in two-cell-high
digits into a tilemap; `StartWidgetMotionPath` gives a sprite widget
a path of four keyframes (horizontal, then vertical).

## The play scene (ov020)

ov020 is the screen that plays microgames one after another: a session.
Its types are in [microgame_play.h](../include/wwdiy/microgame_play.h).

### The object and its presentation

The scene object (`MicrogamePlay`, 0x422EC bytes in ov020's own objects)
starts with the scene base (above): the control at `+0x38`, a virtual base
found through `vtable[-3]`. ov020 builds it complete itself (vtables
`021E7C5C`, `021E7CBC`, `021E7DBC`), but in play a slot B overlay
(ov021-ov026) constructs a subclass, one per stage (ov021 Mona, ov022 Jimmy T., ov023
Ashley, ov024 Orbulon, ov025 9-Volt, ov026 the TV stage of every other
set): `ConstructAshleyStage` (ov023, `021E8080`) calls ov020's base constructor (`021DE4E0`) with its table of
vtables, adds its own members after `0x422EC` and puts the virtual base at
its end (`0x4606C` there). `DestructMicrogameRuntimeSceneBase` is the
matching base-object destructor.

The presentation lives in the subclass: ov020 calls virtual slots 43-78 of
the scene at every phase of a session (`MicrogamePlayScene` in the header
names them, and each stage's functions carry the names, such as
`MonaStage_OnWon`: `startIntro`, `updateCommand`, `onTimeUp`, `onWon`, `onSpeedUp`,
`onBoss`, `onLevelUp`, `onGameOver`, `onPause`, ...). In ov020's own vtable
they are empty except 45 (`IsPlayIntroDone`: time >= 600 ticks), 75
(`IsSessionIntroDone`: 240 ticks) and 44 / 74 (`StartPlaySession`). Which
slot B overlay is loaded (and so how a session looks) is chosen outside
ov020.

### The step machine

The widget list at `+0x2704` (`stepList`) calls the member function stored
in its `step` callback (`+0x2760`) every frame, with the control at `+0x38`
as receiver. Every step routine moves the scene on by copying an entry of
the table `data_ov020_021E77E0` (29 member function pointers, `enum
PlayStep`) into `step`, lowering the adjustment by 0x70 (see "Callbacks");
buttons and the screen fade use the same table for their press handler
(`+0x6C` of a widget) and the callback they run when their animation ends
(`+0xB4`). `__sinit_ov020_021E773C` makes the same conversion with a
`static_cast` when it copies entries 7, 16, 14 and 10 into the button
tables of the pause menu (`021E7A94`) and the score panel (`021E790C`).

| Entry | Routine | Phase |
| --- | --- | --- |
| 25 | `UpdateSceneScroll_021E0D74` (not matched) | set modes only (2, 10): the scrolling screen before a set, 182 ticks (330 for `gPlayRoundRule` > 4), skippable; then `StartPlayIntro` (or `StartPlaySession` when skipped). Started by `StartPlayOpening`, which the scene's init (`021DF314`) calls |
| 24 | `StepPlayIntro` | the intro: set by `StartPlayIntro` with slot 44 (`startIntro`), one tick per frame until slot 45 (`introDone`) or skip input, then `StartPlaySession` |
| - | `StartPlaySession` | sets the session up (lives, screens, palettes, widgets, labels), picks the first game and starts the first round |
| 5 | `RestartPlaySession` | start (or restart) a session: score, level, `gamesInLevel` 0, tempo 120, round list reset; then the session intro (`StartPlaySessionIntro`, slot 74) |
| 15 | `StepPlaySessionIntro` | the session intro: as entry 24 with slot 75 (`sessionIntroDone`) |
| 19 | `021E11F0` (not matched) | set by `StartPlayRound` with slot 47; the round intro (0-120 ticks). It calls `LoadPlayRoundGame`, which loads the round's microgame |
| 21 | `ZoomCommandText` | the command text's own per-frame callback (set by `StartPlayRound`, cleared at the result): shown from 105 to 165 ticks, shrinking from twice to full size until 120 |
| 9 | `StepPlayCommand` | the microgame starts at 120 ticks; 10 ticks of slot 51 (the command), then slot 52 |
| 17 | `StepPlayMicrogame` | play: slot 53, the countdown, the runtime; at time up slot 54 |
| 2 | `StepPlayTimeUp` | 5 more ticks of the runtime (slot 55), then slot 56 |
| 6 | `StepPlayResult` | result: 10 ticks of slot 57, then a life lost or slot 58 / 59 / 60 |
| 3 | `StepPlayOutro` | outro (slots 61-63) until `playLength + 240` ticks, then what comes next (below) |
| 4, 28 | `StepPlaySpeedUp` | speed-up screen: slot 64, then 240 ticks of slot 65 |
| 0 | `StepPlayBossIntro` | boss screen: slot 66, then 240 ticks of slot 67 |
| 8 | `StepPlayLevelUp` | level-up screen: slot 68 (`StartPlayLevelUp`), 480 ticks of slot 69 |
| 20 | `StepPlayGameOver` | game over: slot 70, slot 71 until `playLength + 480`, then the score panel and slot 72 |
| 27, 26 | `StepPlayScoreScreen`, `StepPlayScoreScreenIdle` | score screen: time loops every 240 ticks, slot 73 |
| 23 | `PressPauseButton` | press handler of the pause button: animation 14 on it, then the pause (`TogglePlayPause`) |
| 7 | `StartTransitionAndSetCursor_021E0A54` | press handler of the pause menu's continue button; its animation then runs entry 11 |
| 11 | `ResumePlay` | unlocks input and ends the pause |
| 14 | `PressRetryButton` | press handler of the score panel's retry button: its animation then runs entry 5 |
| 10, 16 | `StartTransitionAndSetCursor_021E0AE0` | press handler of the quit buttons (score panel, pause menu): their animation then runs entry 18 |
| 18 | `QuitPlaySession` | quit: music fade, screen fade (`+0xD564`), then entry 1 |
| 1, 13 | `LeavePlayScene` | leave the scene: flags the scene manager (`+0x10`, `SetSceneDirtyFlag`), stops the sounds, marks the set's menu entry cleared, writes a dirty save |
| 12 | `0200FC40` | not seen in use |
| 22 | `SetAnimation2` | animation 2 on `widgets7114[0]`; not seen in use |

### Time and speed

The scene keeps its own clock, `time` (`+0x411E4`), in 20.12 ticks. Most
steps add `(gPlayTempo << 12) / 120` per frame, so at tempo 120 one tick
per frame and every phase gets shorter as the tempo rises; the intros, the
level-up and score screens add one tick per frame. A round, in ticks from
its start:

| Time | Phase |
| --- | --- |
| 0-120 | round intro (entry 19, not matched), which loads the microgame (`LoadPlayRoundGame`); from 105 the command text zooms in |
| 120-130 | the microgame runs; the command is shown |
| 130 to time up | play; the countdown "3", "2", "1" appears on the runtime's cues (sprite animations 3-5 of the countdown), the image growing from scale 0 by 0x200 a frame; the command text disappears at 165 |
| `playLength` + 120-125 | time up, the runtime still running |
| `playLength` + 125-135 | result |
| `playLength` + 135-240 | outro |

`playLength` (`+0x41200`) is 240 or 480 ticks from `data_ov020_021E7610`
by the game's length byte (32 or 64 steps of 7.5 ticks); for an untimed
microgame (`runtime.untimed`, set for length 2 or a boss game) the play
step stores the measured length when time runs out.

`gPlayTempo` (`data_020C0B70`) is the session's speed in bpm, 120 at the
start. `SetSceneTimerFields` gives it to the runtime (so the microgame and
its music speed up too) and `SetPlayMusicTempo` sets both music players'
tempo ratio to tempo / 120 and raises their pitch by 6 semitones per 120
bpm, in whole semitones. The round selectors change it (below).

### Pause

The pause button (`pauseButton`, `+0xD3F4`; top right at (227, 14), shown
during rounds) runs entry 23. `TogglePlayPause` toggles
`paused` (`+0x411D8`; not in `PLAY_MODE_UNTIL_WON`): pausing wakes the
scene's thread, hides the step list, `list2C2C` and the round buttons,
shows the pause menu (`+0x6684`), keeps both screens' layer masks in
`savedLayers` and shows only sprites, stops the display's sounds and
sequence players 11-15, pauses both music players, plays effect 0x20,
calls slot 76 and turns both backdrops black; resuming undoes it with
effect 0x1F, slot 77 and white backdrops. Both also flip bit 6 of byte 5 of
`data_021A2B3C` (the object `InitLidCallbacks` gets; meaning unknown). While
paused every step calls slot 78 and returns. The pause menu has three
items (`pauseMenuItems`): one without a handler, continue (entry 7) and
quit (entry 16); in `PLAY_MODE_SETS_TO_BOSS` quit is hidden and continue
centred.

### Round sets

`SelectNextRoundEntry` clears the round list's flags and, in the set modes,
runs the selector of `gPlaySet` (`data_021A2C78`); the selector picks the
next game (`rounds.selectedKind` / `selectedId`, loaded by
`LoadPlayRoundGame`) and sets `speedUp` / `boss`. An entry's kind is the
save group `LoadSaveRecordToBuffer` loads from: 0 the save's game slots
(`SaveRecord.groupSlots[0][id]`, tested with `GetSaveRecordTableEntry`), 1
the built-in games (0-89, 18 per set; 90-94 the boss games). Every
selector refills its list when the round number reaches a multiple of the
count and shuffles it (`ShuffleIndexes`, Fisher-Yates on the ITCM
random state `data_01FFE200`).

| Set | Selector | Games | Tempo |
| --- | --- | --- | --- |
| 0 | `SelectSet0Round` | built-in 0-17, 11 per cycle | "4 and 7" rule (`ApplyTempoRule47`) |
| 1 | `SelectSet1Round` | built-in 18-35, 13 per cycle | per-cycle rule (`ApplyTempoRulePerCycle`) |
| 2, 3, 4 | `SelectPresetRoundEntry_021E582C` / `_021E5BF8` / `_021E5FC4` | built-in sets 2-4, 12, 12 and 13 per cycle | "4 and 8" rule (`ApplyTempoRule48A/B/C`) |
| 5 | `SelectAllSetsRound` | one group of every set per cycle for three cycles, then all 90 | as "4 and 8" over 13-game cycles; boss game 90 + cycle % 5 |
| 6 | `SelectPresetRoundEntry_021E6E74` | the 40 ids of `data_ov020_021E76EC` | 160, +5 per game, up to 260 |
| 9-13 | `SelectSavedSetRound` | the save's game slots (set - 9) * 18 .. + 17 | rule of set `gPlayRoundRule` (0-4) with its boss game 90 + rule, else +10 every 5 games; up to 220 |
| 14 | `SelectSavedRound` | the save's 90 game slots | +10 every 5 games, up to 220 |
| 15 | `SelectFastSavedRound` | the save's games | 160, +4 per game, up to 240 |
| 18, 20 | `SelectMixedRoundEntry` | all 90 built-in and the save's games | as set 5 |
| 19 | `SelectListedAndSavedRound` | the 40 listed and the save's games | 160, +4 per game, up to 240 |

Sets 0-4 bring their games in over the first cycle in three groups (at
games 0, 4 and 8; 0, 4 and 7 in set 0: `data_ov020_021E765C`-`021E76E2`,
`gSetNGroupM` in the header) and shuffle all 18 from the second cycle;
their last game of a cycle is the boss game 90 + set. The tempo rules:

- the "4 and 8" rule (`ApplyTempoRule48A/B/C`; "4 and 7" in
  `ApplyTempoRule47`): +10 at the start of cycle 1, +24 at later
  cycles; at games 4 and 8 of cycles 0-1 +10 and the speed-up flag; the last
  game of a cycle is the boss game, -20; +4 per game from cycle 2;
- the per-cycle rule (`ApplyTempoRulePerCycle`): +20 (cycles 1-2) or +30
  and the speed-up flag at the start of every cycle; the last game is the
  boss game;
- `PLAY_MODE_THREE`: +60 per game; `PLAY_MODE_TEMPO_RISE`: +5 per game.

`IsPlayIntroSkipped` decides whether the intros can be skipped: once the
menu entry `gPlayRoundRule` is cleared (`SaveRecord.stageState` 2) or
in sets 9-13, a touch or the A button skips.

In `PLAY_MODE_SETS` with set 1 every game has a music cue (13 cues of 4
sequence numbers from `0x181` and `0x20D`, their data loaded by turns into
sound slots 1 and 2, then `0x1B5` before the boss), and set 20 plays the
microgames mirrored (`runtime.flipX`; the command text is mirrored with it).

### Lives, score and the end of a session

- **Lives** (`+0x411F4`): `StartPlaySession` starts with `gPlayMaxLives`
  (`data_021A2C44`). `StepPlayResult` takes one for a lost
  game (if any are left). After a won game with the round list's `boss` (or
  `flag6`) set and fewer lives than `gPlayMaxLives`, the result calls slot
  60 instead of 58 (not in `PLAY_MODE_SETS_TO_BOSS`) and the outro gives the
  life back.
- **Score** (`gamesPlayed`, `+0x411F8`): `StartPlayRound` adds 1 for every
  game started (capped at 99999999); the selectors use it as the round
  number, and the score panel shows it capped at 999. `InsertPlayHighScore`
  inserts it into the best scores (`gPlayHighScores`, `data_021A2C6C`,
  `gPlayHighScoreCount` = `data_021A2C70` of them) and sets `newHighScore`
  (`+0x41208`) and the save's dirty byte. `StepPlayGameOver` highlights the
  row equal to the score.
- **Levels**: in sessions where `HasLevelUps` holds (mode 2 with
  `data_021A2C80` 0-4), the end of a boss game goes to the level-up screen
  (`StartPlayLevelUp`: `level` `+0x411FC` + 1, `gamesInLevel`
  `+0x4120C` back to 0, the pause button hidden).

After the outro, `StepPlayOutro` asks `IsPlaySessionOver` (by
`gPlayMode`, `data_021A2C38`): modes 1, 7, 8 and 11 end after one game, 3
after three, 6 once a game is won, 10 after the boss game or the last
life, the others (0, 2, 4, 5, 9) at 0 lives when lives are counted. If the
session goes on, the next game is picked (above); then the scene shows the
level-up, speed-up or boss screen, or starts the next round. If it ends:
modes 1, 3 and 6-11 fade out and leave (mode 10 records the score); the
others show the game-over screen, put the tempo back to 120, record the
score and open the score panel, whose retry button starts a new session.
Leaving (`LeavePlayScene`) marks the menu entry `gPlaySet` cleared
(`SaveRecord.stageState` = 2) in modes 2 and 10 and writes the save
when it is dirty (not in mode 10).

What `LoadPlayRoundGame` loads, by mode: modes 2 and 10 the round list's
selection; 8 and 9 the creation at `SaveManagerHigh.unknown28b54` of save
group 8 or 9 (every round in mode 9); 4 the next save id of `gPlayList`
(`data_020C0B74`, `gPlayListLength` = `data_021A2CAC`) read from the card;
the others nothing (the loaded game, `gPlayGame` = `data_021A2C54`, stays:
modes 5 and 6 *probably* replay one game). `StartPlayRound` clears
`gPlayGame` in modes 0, 2, 3, 4 and 10. The code differences of each mode
are in `enum PlayMode`.

### Round list (`+0x409AC`, `PlayRoundList`)

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x000` | `scene` | set by `RestartPlaySession`; `SelectNextRoundEntry` and `IsPlaySessionOver` do nothing (end the session) without it |
| `0x004` | `speedUp` | set with a tempo rise; the outro then shows the speed-up screen |
| `0x005` | `boss` | set by the tempo rules for the last game of a cycle, played 20 bpm slower; the selectors then pick a boss game (90 and up); a won one gives a life back; ends a mode-10 session |
| `0x006` | `flag6` | tested with `boss` by the life and level checks; no matched code sets it |
| `0x008` / `0x408` / `0x40C` | `order[256]`, `count`, `entries[256]` | the shuffled list the selectors fill (kind, id) |
| `0x80C` / `0x810` | `selectedKind`, `selectedId` | `LoadPlayRoundGame` loads this game in modes 2 and 10 |

### Controls

The scene's widgets share one layout (`PlayWidget`, 0x170 bytes; as
`SceneSprite` in scene.h and `GraphicsWidget` in the graphics editor):
`timer` `+0x0C`, position `x`, `y` `+0x14`, *probably* a touch area `+0x1A`
/ `+0x1C` (0x18 x 8 for the pause button), flags `+0x20` (bit 3 visible),
`motion` `+0x24`, `receiver` `+0x58` (the scene's control), a per-frame
`step` callback `+0x5C`, a `press` handler `+0x6C`, the animation-end
`done` callback `+0xB4`, `id` `+0xBC`, the sprite image `+0xC8` with its
scale at `+0xD4` / `+0xD8` (0x1000 full size, negative mirrors) and bit 0
of `+0xDF` (`scaled`, set where the scale is used), and the sprite
attributes `+0x164`, whose bits 12-15 the scene sets to 9 (*probably* the
OAM palette). `PlayButton` (0x174) adds a flag byte at `+0x172` (bit 6 set
for a shown round button). `PlayList` (0xD8): `timer` `+0x0C`, `receiver` /
`step` `+0x58` / `+0x5C`, `done` `+0xB4`. `PlayLabel` (0xDC): position
`+0x14`, `highlighted` `+0xD8`. The fade (`SceneFade` of wwdiy/menu_ui.h, 0xDC): bit 0 of `+0x21`,
`motion`, `receiver`, `done` `+0xB4`, `sound` `+0xC0`.

### Scene fields

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x0010` | `manager` | passed to `SetSceneDirtyFlag` when the scene ends (*probably* the scene manager, as in other scenes) |
| `0x0038` | `control` | the second base class; every `receiver` points here; slots 3, 8, 9 called by scene slots 5, 9 and `ShutdownSceneThread` |
| `0x0058` | `controlFlags` | bit 7 set by the button handlers, cleared by `RestartPlaySession` and on resume (*probably* locks input) |
| `0x24C8` | `sprites[4]` | four file pairs loaded by the init: heap blocks (freed by `ShutdownSceneThread`) and the results of `LoadAndRegisterPaletteFile` / `LoadAndRegisterTextureFile`, which widgets get in `SetSpriteAnimParams`: [0] the scene's widgets, [1] text (the command text; its first value goes to every `BuildTextGlyphs`), [2] `widgets7114`, [3] the round buttons (not in mode 7) |
| `0x2508` | `surfaces[4]` | `CanvasSurface`s; `surfaces[2]` is the BG canvas sent to both screens, `surfaces[3]` the main OBJ one |
| `0x25A8` | `resources[6]` | [0] and [1] the BG and OBJ palettes (`LoadPaletteResourceAt`) |
| `0x2704` | `stepList` | see "The step machine"; also draws the display's 15 objects, `widget27DC`, the countdown and the command text |
| `0x27DC` | `widget27DC` | at (128, 192); hidden at round start and at the result |
| `0x294C` | `countdown` | the "3", "2", "1" widget at (16, 154) |
| `0x2ABC` | `commandText` | the command text (`DrawRemappedSpriteText` in `LoadPlayRoundGame`) at (128, 96); its `step` is entry 21 |
| `0x2C2C` / `0x2D04` | `list2C2C`, `widgets2D04[40]` | 40 widgets with animation 15 and `id` = index; hidden at set-up and during the pause |
| `0x6684` / `0x675C` | `pauseMenu`, `pauseMenuItems[3]` | see "Pause" |
| `0x6BAC` | `gameOverPanel` | shown when a session with lives ends |
| `0x6C84` / `0x6D5C` | `scorePanel`, `scoreButtons[2]` | the score panel with labels 2-11 and the retry and quit buttons |
| `0x703C` / `0x7114` | `list703C`, `widgets7114[5]` | the set modes' list (round buttons); hidden while paused |
| `0xBE04` | `roundButtons[8]` | copies of `buttons7844` shown at random x by `StartPlayRound` in some sets (`ShowsRoundButtons`) |
| `0xC9A4` | `labels[12]` | the game's title (8, 24) and subtitle (248, 176) (data `+0x1C`, `+0x48`, cut at `+0x34` / `+0x5A`), the score panel texts; `highlighted` set for the headings, label 7, the score and the matching high score row |
| `0xD3F4` | `pauseButton` | see "Pause" |
| `0xD564` | `fade` | the closing fade, its `done` callback and sound |
| `0xD640` | `runtime` | `MicrogameRuntime` |
| `0x3F824` | `display` | the runtime's `Display`; its object list at `+0x18` (15 entries of 0x118), its sound handle at `+0x10D0` (stopped on pause) |
| `0x409AC` | `rounds` | the round list |
| `0x411C0` / `0x411C8` / `0x411D0` | `effectSounds`, `music`, `music2` | sound handles; the countdown and pause sounds, the two music players |
| `0x411D8` | `paused` | see "Pause" |
| `0x411DC` | `savedLayers[2]` | the screens' layer masks kept while paused |
| `0x411E4` / `0x411E8` | `time`, `previousTime` | scene clock |
| `0x411F4`-`0x4120C` | `lives`, `gamesPlayed`, `level`, `playLength`, `newHighScore`, `gamesInLevel` | above |
| `0x41204` | `paletteCycleTime` | `UpdatePlayPaletteCycle` adds the frame time and shows colour row (ticks / 4) % 3 of `data_ov020_021E761C` in OBJ palette entries 245-248 |
| `0x41210` | `roundButtonCount` | how many of `buttons7844` `StartPlayRound` shuffles |
| `0x41218` / `0x41224` | `fontLarge`, `fontSmall` | `BuildTextGlyphs` arguments for 32 and 16 px text (*probably* fonts) |
| `0x4122C` | `thread` | the scene's thread, ended by `ShutdownSceneThread`, woken on pause |

## Save data

### Save record and manager

The first part of the main range (`0x02028000`-`0x0202D6xx`) is the save
system. Its types are in [save.h](../include/wwdiy/save.h): `SaveRecord`
(the 0x3000-byte record), `CreationHeader` (the 0x100-byte header of every
saved creation) and `SaveManager` (the global `gSaveManager`, proposed
`gSaveManager`). `gBackupDevice` is the backup device every cartridge access
goes through (proposed `gBackupDevice`).

**Kinds.** Most save tables are indexed by the kind of creation
(`enum SaveKind`): 0 game, 1 record (song), 2 comic. Evidence:
`GetSaveBlockOffset` puts kind 0 in 0x10000-byte blocks from 0x120000,
kind 1 in 0x2000-byte blocks from 0x920000 and kind 2 in 0x3800-byte blocks
from 0xA20000 (`GetSaveRecordSize`: 0x10000, 0x2000, 0x3800); the built-in
files are `G/.../*.GP`, `R/.../*.RP`, `M/.../*.MP`; `0x0202B318` resets kind
1 work data with `ClearTrackEntryFlags`.

**Cartridge layout**: two copies of the record at 0 and 0x3000
(`SaveManager.copyIndex` picks the one written next); eight
double-buffered 0x10000-byte blocks at 0x20000 + (block * 2 + bank) * 0x10000,
the bank kept in `SaveRecord.blockBank` (`ToggleSaveBlockBank`,
`WriteChecksummedSaveBlock`); then the creation blocks per kind.

| Record field | Offset | Evidence |
| --- | --- | --- |
| `blockBank[8]` | `0x18` | -1 at creation; flipped by `ToggleSaveBlockBank` |
| `creationsShipped` | `0x6BC` | per kind; `0x0202B318` adds 1 before resetting that kind's work data after one is shipped; forum threads at 1-40, medals 52-69 |
| `jobsShipped` | `0x6C8` | per kind, the same for jobs and lessons (`0x0202B380`) |
| `jobStatus`, `techniqueStatus` | `0xA6D`, `0xA94` | the 16 jobs and the dojo's 32 techniques |
| `groupPairSlots`, `groupSlots`, `extraSlots`, `smallSlots` | `0x6D4`-`0x94F` | slot entries: id + 1 in the low byte, flags `0xE000` placeholder (data still in work buffer 1), `0xC000` built-in Mn file, `0xB000` built-in G/B file |
| `itemStatus[3][95]` | `0x950` | status of built-in item i of a kind (file `GetBuiltinMnPath(kind, i)`): 0 none, 1 obtained, 3 done; 90 used in 5 rows of 18 |
| `lessonStepsDone[3][3]` | `0xA8B` | per kind, steps done of the D.I.Y. 101 lessons; `SetSceneRecordProgress` writes it |
| `unknown0ab4`-`bestScores` | `0xAB4`-`0x2649` | sales and scores per shelf slot (and per built-in game), swapped with the slots (`SwapGroupSlots`) and cleared with them (`ClearGameSlotTables`) |
| `stageState[22]` | `0x2A82` | the Game Blender's stages: 0 locked, then 1 or 2 |
| `stageScores[22][3]` | `0x2A98` | the best three scores per stage, shown 0-999 by `ShowEntryScoreDigits` |
| `medalState[120]` | `0x2C31` | per medal (text: message 0x39007A + medal); 0 -> 1 by `UpdateMedals`, +2 by `GiveMedalRewards` (+2 more with a reward) |
| `editTime` | `0x2CB0` | per kind, frames; medals at 1-50 hours (216000 frames each) |

`CreationHeader`: versions `0x11` at `+0` and `+2` (`IsValidArchiveHeader`
wants both above `0x10`), `packedSize` at `+4` (nonzero for an LZ-packed
body), magic `"DSMIO_S"` at `+8`, header and body checksums at `+0x10` /
`+0x14`, `previewSeed` at `+0x18`, kind at `+0xA4`, origin at `+0xA5`, the
package number at `+0xCF`-`+0xD9` (printed as G-WARI-0016-001: kind letter,
code, number + 1, times passed on), the sales rating at `+0xEA`, and at `+0xDA`-`+0xFF`
the author: MAC address, creation day and save id of the save that made
it, and a 16-byte device id (`IsCreationFromThisSave`, which only
compares them).

`SaveManager` after the record: two 0x10000-byte work buffers (`0x3000`,
`0x13000`), 91 creation headers (`0x23004`), then from `0x28B04`: `copyIndex`,
`dirty`, the arguments of the last `LoadCreation`, `loadState`
(0 idle, 1 async ROM file read, 2 card read thread, 3 worker thread;
`UpdateSaveLoad` steps it), `writeKind`/`freeId`
(`SetGroupAndFindUnused`), the two day-check bytes set by `LoadLatestSave`,
`writeRecord` (the creation to write), `pairSlot[3]`, `selection[3]`, an
`FSFile` at `0x28B58`, an `OSThread` at `0x28BA0` and its 0x1000-byte stack.

`data_021CAD24` is `gSaveManagerHigh`, not an application state: it is
`gSaveManager + 0x28000` exactly, and every offset used from it is a
`SaveManager` field (`+0xB04` `copyIndex`, `+0xB08` `dirty`, `+0xB0C` /
`+0xB10` load arguments, `+0xB2C` `writeRecord`, `+0xB34` `pairSlot[1]`,
`+0xB48` `selection[0]`, `+0xB54`). The editors' "game being edited" at
`+0xB2C` (`data_021CB850`) is `SaveManager.writeRecord`. Both it and
`data_021A57A6` (`gSaveManager.record.stageState`) are linked as
symbols of their own, so the sources name them separately.

Medals (`UpdateMedals`, enum `Medal` in its source): each character's games
or records in stock, Game Blender stages unlocked and scored, all comics,
full shelves, jobs, techniques, creations and job games shipped, hours with
each MakerMatic, a full forum, connections to a Wii or a friend's DS,
products sent and received, friend codes, design challenges, days played,
the staff credits. Thresholds are the tables
at `0x020B7B64`-`0x020B7C64`.

### Saved microgame

A saved microgame is the 0x10000-byte creation the editors change and the
runtime decodes. The layout is in [microgame.h](../include/wwdiy/microgame.h)
(`GAME_*`, `SavedObject`, `SavedArt`, `RULE_*`, `START_*`).

| Offset | Size | Contents | Evidence |
| --- | --- | --- | --- |
| `0x0000` | `0x100` | `CreationHeader` (save.h): versions 0x11, magic `gCreationMagic` (`data_020B7D00`), kind 0, author fields, `packedSize` (`+4`), `previewSeed` (`+0x18`) | `InitMicrogameArchive`, `ValidateLoadedCreation`, `BuildGamePreviewTiles` |
| `0x0100` | `0x3000` | background, 192 x 128 pixels in 4-bit tiles, 24 tiles a row; pixel 0 is empty | `HasBackgroundPixels` (words 0 and `0xEEEEEEEE` count as blank), `0x0202C934` |
| `0x3101` | 1 | `GAME_NO_BACKGROUND`: 1 until a background is started | `ClearGameBackground` sets it, `StartGameBackground` and `CopyGameBackground` clear it, `HasBackgroundPixels` reads it |
| `0x3104` | `0x8000` | art blocks: 256 blocks of 16 x 16 4-bit pixels (0x80 bytes) | `CopyObjectFrameTiles`, `FindEndOfObjectTiles`, `CompactObjectArtBlocks` |
| `0xB104` | 15 x `0x88` | object records (`SavedObject`, below) | `IsObjectSlotUsed`, `GetObjectSize`, ... |
| `0xB8FC` | 15 | per-object lock bytes of the graphics editor (docs/graphics_editor.md) | |
| `0xB95A` | `7 + 2 * 0x114` | the song: a `MusicSong` with two patterns (`GAME_SONG_PATTERNS`); its first byte is `GAME_TIMER_SETTING` | `InitMicrogameArchive`, `InitGameSongPatterns`, `IsGameSongPatternUsed`, `GetMicrogameMusicCell_*` |
| `0xBB89` | `0x2A30` | packed rules (`SavedRules`), then the win conditions at `0xE5B9` | the rule routines |
| `0xE5F6` | 15 | `GAME_OBJECT_ORDER`: object numbers, front first | `GetMicrogameObjectSlotOrder`; `CopyMicrogameObjectRules` and `StoreObjectRule` shift it and put the new object first; `ClearObjectRule` removes one |
| `0xE605` | 1 | length setting (`enum MicrogameLength`) | see "Timing and length" |
| `0xE606` | 15 | `GAME_OBJECT_RANK`: each object's place in the order | `RebuildObjectOrder` |
| `0xE615` | 1 | `GAME_LOCKED`: nonzero makes the ov019 lock checks (`0x022063DC`, `0x02206430`, ...) report locked unless the editor mode is 0 or 1 | |
| `0xE619` | 1 | `GAME_LESSON_WIN_EDIT`: *probably* allows win-condition edits in a lesson | ov019 `IsWinConditionsLocked` reports locked in a lesson while it is 0; `PrepareLessonTemplateRules` sets it for lessons 8, 16, 24, 32, which clear every win condition |
| `0xEA6C` | 5 words | `GAME_EDIT_STATS`: editing frames (`[2]`, capped at 648000) and preview plays (halfword `+0xE`, capped at 800) | docs/microgame_editor.md |
| `0xEA80` | `0xC00` | `GAME_PREVIEW`: 96 x 64 thumbnail, 12 x 8 4-bit tiles | `BuildGamePreviewTiles` |
| `0xF680` | 5 | `GAME_PART_UNPAINTED`: 1 while a part of a job's game is unpainted | `InitMicrogameArchive`, ov015 |

`InitMicrogameArchive` makes an empty game: the header, song tempo 6
(120 bpm, stored twice), one pattern in use and one pattern slot, the
blank mark of both patterns, and `ClearGameBackground`.

`SavedObject` (0x88 bytes at `0xB104 + object * 0x88`): `size` `+0x00` (art
is (size + 1) * 16 pixels square; a frame is (size + 1)^2 art blocks:
`GetObjectSize`, `GetObjectFrameTileCount`, `FindEndOfObjectTiles`),
`used` `+0x01` (`IsObjectSlotUsed`; `DeleteObjectArt` clears it), `name`
`+0x02`, `arts[4]` `+0x15` (0x1C bytes each), `stageOffsetX` / `stageOffsetY`
`+0x85` (where the art stands over the background in the graphics editor, from
the stage's centre; the AI editor's first start position).

`SavedArt`: `rate` (`+0`, index into the frame-time tables `data_020B7D3C`
and `data_020B7D60`; `GetSavedArtRate`), `frameCount` (`+1`;
`GetSavedArtFrameCount`), `frameTiles[4]` (`+2`, the first art block of
each frame; `GetSavedArtFrameBlock`), `name[18]` (`+6`). `FindEndOfObjectTiles`
returns the end of the used blocks; `CompactObjectArtBlocks` (proposed
`CompactObjectArtBlocks`) packs the frames of all objects to the front of
the blocks and rewrites `frameTiles`, which `DeleteObjectArt` calls after
deleting an object's art.

### Loading a creation and the thumbnail

`ValidateLoadedCreation(creation, kind, scratch)` runs after a creation
is read: a bad header checksum (`IsCreationHeaderChecksumValid`: ByteChecksum of
the header with `packedSize` and both checksums zeroed) or header clears
the 0x100-byte header; a packed body (`packedSize` nonzero) is copied out
and unpacked behind the header with `0x02095860` (NitroSDK
`MI_UncompressLZ8`); a bad body checksum (`IsCreationBodyChecksumValid`)
resets the creation to an empty one of its kind; a good game gets its
object order rebuilt and both checksums recomputed.

`BuildGamePreviewTiles` runs the start state of the game in a temporary
`MicrogameRuntime` seeded with `CreationHeader.previewSeed`, draws it at
half size into a 12 x 8-tile canvas with `0x0202C934` (proposed
`DrawMicrogameThumbnail`: background, then objects at their positions)
and copies the canvas into `GAME_PREVIEW`. ov008 draws its record slot
previews with the same routine at full size.

### Creation helpers

| Routine | What it does |
| --- | --- |
| `IsMicrogameObjectNameTaken`, `IsObjectAnimationNameTaken` | another used object (art with frames) already has this name: `SavedObject.name`, `SavedArt.name` |
| `CopyNameWithCyclingSuffix`, `CopyNameWithAlternateSuffix` | copy a 19-byte UTF-8 name; with `cycle` set, step a two-byte suffix U+0700-U+070E (15 values, after up to 8 characters) or U+070F-U+0712 (4 values, after up to 9), *probably* number glyphs of the font |
| `IsObjectInFrontOf` | `first` is before `second` in the object order |
| `CopyMusicPattern` | copies a `MusicPattern` |
| `InitBlankRecord` | makes an empty record: 0x2000 bytes, 24 blank patterns, tempo 6, 24 patterns played and 24 slots |
| `AreRecordsEqual` / `Medium` | creation equality over 0x2000 (record) and 0x3800 (comic) bytes |
| `IsRecordSongPatternUsed` | `IsGameSongPatternUsed` for a record's song |
| `IsComicPanelDrawn` | one of four 0xC00-byte pixel blocks after a comic's header has a nonzero word (*probably* its four panels) |
| `DrawObjectArtIcon` | a 16 x 16 icon of an object's art with a frame |
| `DrawScaledObjectFrame`, `IsObjectFrameAreaEmpty` | draw a frame scaled; the preview only tests whether an area of a frame is empty |
| `FormatTwoLineText` | two 18-character lines to `"first\nsecond"` |

## Tutorials

The tutorials are command files `TutG1_1.E`-`TutG3_8.E` (game, three series
of 6, 8 and 8 lessons), `TutR1_1.E` (record) and `TutM1_1.E` (comic), named by
`data_020B7D94` (files 0-5, 6-13, 14-21, 22, 23).
`StartTutorial(script, kind, series, level)` picks the file
(series 3 through `data_020B7D74`: 15-20, 14, 21) and starts it. A command
is 0x44 bytes (`TutorialCommand`): an opcode, 0 or 0x4A ending the file, 36
a label (`JumpToScriptLabel`). `TutorialScript`: the loaded commands
`+0x04`, a copy of the current command `+0x08`, a call stack of (file,
index) pairs `+0x8C` with its depth `+0xCC`, `file` `+0xD0`, `index`
`+0xD4`, `count` `+0xD8`, a message bank `+0xDC`, and kind, series and
level `+0xE0`-`+0xE8`.

## Globals and tables

| Address | Name (proposed) | Contents |
| --- | --- | --- |
| `020B7D0C` | | steps per length: 32, 64 (time-up and countdown checks) |
| `020B7D28` | | speeds: 0x800, 0x1000, 0x1800, 0x3000, 0x6000 (20.12 px/tick) |
| `020B7D3C` / `020B7D60` | `gAnimationFrameTimes` / `gDisplayFrameTimes` | time per frame: 0x3C000, 0x1E000, 0xF000, 0x7800, 0x3C00 (runtime / display) |
| `020B7D50` / `020B7D58` | | music volumes and pans |
| `020B7D74` / `020B7D94` | | tutorial series 3 files; tutorial file names |
| `020B7EF0` | `gPromptCycleColors` | the three colours of the prompt palette cycle |
| `020BA9C0` | | NitroSDK sine/cosine table (motion) |
| `020BFC00` | `gNoCallback` / `gSceneNoCallback` | the empty member callback |
| `020C0B70` ... `021A2CAC` | `gPlay*` | the play session globals (below) |
| `020C1478` | `gSceneSteps` | the scene base's callback table |
| `020C94F4` | `gScreens` | two 0x128-byte screen settings (main, sub): `+0x0C` busy (no skip input while set; kept by `InitializeScenePromptControls`), `+0x10` visible layers (DISPCNT bits 8-12: 0x1D in play, 0x10 paused, 0x11 in the set intro), `+0xB4` BG0-3 scroll; `+0x14`, `+0x48`, `+0x60`, `+0x64`, `+0x6C` set to fixed values, meaning unknown |
| `021A0A38` | `gFont` | the font of the prompt, message bar and sprite texts |
| `021A0A6C` | `gPalettes` | palette buffers `{?, u16 *colors, ?}`: main BG, main OBJ, sub BG, sub OBJ (`GetSpriteShapeSizeIndex(0x14)` = 0, `(0x24)` = 2), then [4] the main BG extended palette, [5] sub BG and [6] sub OBJ (`LoadSceneExtendedPalettes`). Colour 0 of the BG palettes is the backdrop. Elements 1-3 are linked as `data_021A0A78`, `0A84`, `0A90` |
| `021A0AD0` | `gBgLayers` | eight 0x14-byte BG layers, *probably* main BG0-3 and sub BG0-3: tilemaps (`+0x04` screen data, `+0x0A` / `+0x0C` width and height) with a visible byte `+0x10`, set for 0, 2, 3, 4, 6, 7 (the BGs of mask 0x1D). Elements 1, 2, 4, 5, 6 are linked as `data_021A0AE4` (prompt window), `0AF8`, `0B20`, `0B34`, `0B48` (message bar) |
| `01FFE200` | `gRandom` | the ITCM `RandomState` seeded at start-up |
| `021A2D24` / `021CAD24` | `gSaveManager` / `gSaveManagerHigh` | see "Save data" |

Session globals (proposed names; the sources use them through
microgame_play.h's macros): `gPlayTempo` `020C0B70`, `gPlayList`
`020C0B74`, `gPlayMode` `021A2C38`, `gPlayMaxLives` `021A2C44`, `gPlayGame`
`021A2C54`, `gPlayHighScores` `021A2C6C`, `gPlayHighScoreCount` `021A2C70`,
`gPlaySet` `021A2C78`, `gPlayRoundRule` `021A2C80`, `gPlayListLength`
`021A2CAC`. ov004's `ResetSceneModeSettings` resets them (mode 8).

## Matching notes

Shapes the matched sources keep because the plain form compiles to
different code (each one tested with `scripts/same_code.py`):

- **Shifted object base.** Many routines reach object `i` at
  `(u8 *)runtime + i * 0x2A14` and add `0x50` to every field offset;
  `&runtime->objects[i]` compiles differently, so these sources use
  `MICROGAME_SHIFTED_BASE` / `MICROGAME_SHIFTED_OBJECT`. The display does
  the same with its sprites (`DISPLAY_SHIFTED_*`).
- **Callbacks as unions.** `SceneCallback` / `PlayCallback` is a union: as a
  plain struct, a C++ assignment of it compiles into a call to a generated
  `operator=`. Sources that call a callback cast the field to a
  pointer-to-member type of their own; some conversions are written as a
  `static_cast` between member pointers of a class with the control as its
  second base, which lowers the adjustment like the retail code.
- **Run-time library calls.** Some divisions call `_s32_div_f` or the
  unsigned `RuntimeU32Div` (`0x020B4174`) by name and take the quotient or
  remainder from the 64-bit result; written as `/` or `%` they compile
  differently (`StartWidgetMotionPath`, `UpdatePromptPaletteCycle`).
- **Byte offsets.** A few fields are read at a byte offset of an array
  element (`StartPlaySession`, `UpdateMicrogameRuleContacts`,
  `InitializeMicrogameObject`, the scene base destructor's vtable stores);
  the comments say which.
- **Link names.** Struct and method names that are part of a C++ mangled
  link name (`Object_021a0a9c::method_02007a58` in
  `LoadSceneExtendedPalettes`) stay as generated.

The ITCM also holds the NitroSDK `OS_IrqHandler` (`01FFDEDC`) and
`OS_IrqHandler_ThreadSwitch` (`01FFDF44`, assembly matching
`os_irqHandler.c`) and SDK DMA routines (`01FFE0C0`-`01FFE194`).

## Open questions

- Engine: the byte at object `+0x02` and the int at runtime `+0x38`;
  `GAME_TIMER_SETTING` (`0xB95A`, the first byte of the saved song) is
  *probably* the swing setting.
- Display: what calls slot 7 (a search of ITCM and ov020 for `ldr rN, [rM,
  #0x1c]` followed by `blx` found no display call); the sound handle at
  `+0x10C0`, `extraOams` (`+0x117C`), sprite fields `0xDC`, `0xEC`, `0xF0`
  and what the two attached widgets show.
- Scene base: the meaning of `SceneWidget.callbackA4`, `SceneList.flag21`,
  the bytes `0x198` and `0x23E6`;
  which buttons' press handlers are the `DismissPromptWindow_*` routines
  (the button descriptions `data_020C167C`-`data_020C17FC` are not decoded).
- Play scene: what modes 0, 4, 5, 7, 9 and 11 are in the game's menus;
  which slot B overlay goes with which mode; step entries 12 (`0200FC40`)
  and 22 (no user seen); `flag6` (nothing matched sets it); what
  `gPlayRoundRule` is outside the tempo rule (it also indexes the menu
  entry states for the skip check); what `widget27DC`, `widgets2D04` and
  `widgets7114` show; the meaning of `ScreenSettings` `+0x14`-`+0x6C` and
  of `data_ov020_021E763C` (a byte per `SaveManagerHigh.unknown28b54`
  tested in mode 8 by `IsSceneVariantSoundEnabled`, whose result decides
  whether `GetSceneVariantSoundFlag` reports `runtime.won`).
- Save data: what item status 2 means; what the table at `0xAB4`
  was for; what `StartCardWriteThread` does to the copy
  `SwitchSaveCopy` switches to (*probably* clears it).
