# Core engine (main 0x02000000-0x02028000)

The first 160 KB of the main binary is the engine every screen runs on:
boot, the application object and its main loop, the scene manager and its
stack of scene modes, the display settings and the DMA queue, the graphics
layer (VRAM, tilemaps, sprite images, OAM, tagged text), the display object
classes every button, sprite and list is built from, canvas drawing, the
help text line, the microphone, save storage on the game card, the sound
system, local wireless (DS to DS) and the Nintendo Wi-Fi Connection worker.

This document comes from the notes of the core clean-up pass. Names in
backticks are the current symbol names (the pass's renames are applied).
*Probably* marks a reading that the code supports but does not prove.
Addresses without a prefix are in the main binary.

Types:

- [include/wwdiy/system.h](../include/wwdiy/system.h): `Task`,
  `PointerVector`, `SceneManager`, the DMA queue, the display settings
  block (`DisplaySettings`), the NAND driver state (`CardNandState`), the
  backup device, the touch history and the sound system.
- [include/wwdiy/scene_manager.h](../include/wwdiy/scene_manager.h): the
  scene modes (`enum SceneMode`) and their sizes, the overlay IDs, the
  application object (`GameApp`), the lid and the scene heap.
- [include/wwdiy/widget.h](../include/wwdiy/widget.h): VRAM targets,
  tilemap sizes, the sprite image, the OAM system, tagged text, message
  text and banks, the motion (keyframe animation) and its curves, the
  touch shapes.
- [include/wwdiy/display.h](../include/wwdiy/display.h): the display
  object classes (`DisplayObject`, `DisplayContainer`,
  `DisplaySpriteControl`, `DisplayButton`, `DisplayRadioGroup`,
  `DisplayFade`, `DisplayMessage`), their vtable (`enum DisplaySlot`,
  `DisplayMethods`) and the layout record.
- [include/wwdiy/canvas.h](../include/wwdiy/canvas.h): `CanvasBrush`,
  `CanvasBitmap` (CBitmapData) with its tool state, `CanvasTileLayer`.
- [include/wwdiy/scene.h](../include/wwdiy/scene.h): `SceneHelpText`,
  `BgLayer` (the tilemap), `ScreenSettings` (another view of the display
  settings).
- [include/wwdiy/multiplayer.h](../include/wwdiy/multiplayer.h): local
  wireless: `MpMgr` (CMpMgr), `MpSRMgr` (CMpSRMgr), the handles, records
  and states.
- [include/wwdiy/transfer_worker.h](../include/wwdiy/transfer_worker.h):
  the Wi-Fi Connection worker (`TransferWorker`) and the WM callback
  records the local wireless handlers read.

Every header checks the offset of each named field at compile time.

## How a frame runs

### Boot

`main` (0x02000c50) sets up the SDK (ticks, alarms, GX, 3D, touch panel,
PXI, interrupts, the file system and the arena heap). It maps VRAM: bank A
to main BG, B to main OBJ, C to sub BG, D to sub OBJ, and the extended
palette banks. `InitializeBackgrounds` puts both engines in a known state
(BG mode 0 then 3, character bases 1, 1, 1, 5, screen bases 0, 2, 4, 6,
priorities 0-3, no scroll, windows and blending off, an identity BG2
affine matrix, DMA 0 stopped). Then `main` calls slot 2 of the application
object (the global at 0x021a2cd4), `InitGameStartup`, and enters
`RunSceneLoop`, which never returns.

`InitGameStartup` seeds the random generator from the RTC time
(`RTC_GetTime`, seconds of the day), sets up the backup device
(`InitBackupDevice`) and the lid callbacks (`InitLidCallbacks`), and calls
`InitGameSystems(app, 0)`. `InitGameSystems` (0x02027f3c) initialises, in
order: `InitializeSceneRuntime`, the display settings
(`ResetScreenSettings`), the key input, the touch history, the sound
system (`InitSoundStreamHeapAndThread`), the system resource files, the
palette buffers, the BG layers (`ResetBackgroundLayers`), the OAM system
(`InitOamSystem`), the message banks (`ReloadMessageBank`), the tutorial
script globals, the lid state (`InitLidState`) and the save
(`LoadLatestSave`). Last it builds the scene factory and the scene manager
(`CreateSceneManager(app, rootMode)`) with root mode 0.
`ShutdownGameSystems` (0x02027ed0) frees the same in reverse.

### CGameApp and the update chain

The application object is CGameApp (`GameApp`, RTTI string at 0x020c0ba4,
`ConstructGameApp`, vtable 0x020c0cbc). It is 0x20 bytes of its own and a
`Task` as a virtual base at 0x20, 0x44 bytes in all.

| Offset | Field | Notes |
| --- | --- | --- |
| 0x10 | `manager` | the scene manager, a child of the app in its update list |
| 0x14 | `unknown14` | cleared at construction and by `InitGameStartup` |
| 0x18 | `frames` | updates counted while `countFrames` is set |
| 0x1C | `countFrames` | |
| 0x1D | `frameReady` | set by `RunSceneLoop` after the draw; `ClearGameAppFrameReady` clears it |
| 0x1E | `resetEnabled` | 1 at construction: the soft reset keys work |
| 0x20 | `task` | the `Task` (virtual base) |

The update reaches the active scene through four levels of virtual calls:

1. `RunSceneLoop` calls the app's slot 8, `UpdateGameApp(app, 0x1000)`
   (one frame in 20.12). Unless the app's `Task` is paused it counts the
   frame, stores the frame time in the `Task` and runs slot 7,
   `UpdateNonpositivePriorityChildren`, on its update list.
2. The list holds the scene manager. Its slot 5, `UpdateTask`, stores the
   frame time and calls slot 4, `UpdateSceneStack`.
3. `UpdateSceneStack` carries out a pending request (see below), then
   calls the active scene's slot 8 with the frame time.
4. For a scene, slot 8 is `ComponentAdvanceAndUpdate`: it runs slots 6,
   5 and 7, the scene's own frame update being slot 5 (for example
   `UpdateShopFrame` in the shop).

The draw is the same: the app's slot 11 (`DrawGameApp`) calls slot 10
(`DispatchCollectionItems`), which calls slot 7 of every list member from
last to first; the scene manager's slot 7 (`CallVirtual18IfInactive`)
calls slot 6 unless hidden, which calls the active scene's slot 11
(`CallVirtualUpdateIfActive`): slots 10 and 9 unless the scene's `Task`
is hidden.

### RunSceneLoop

`RunSceneLoop` (0x02027d34), each frame:

1. The soft reset (see [The lid and the soft reset](#the-lid-and-the-soft-reset)).
2. The app's update, skipped while the screens are off and
   `gLid.lid.pauseWhenOff` is set.
3. The app's draw.
4. One `RequestWorkerUpdate` for the Wi-Fi worker, when it exists
   ([The Wi-Fi Connection worker](#the-wi-fi-connection-worker)).
5. `frameReady = 1`, then `OS_WaitVBlankIntr`.
6. After the VBlank, the services in this order: `RunPendingDmaFill` and
   `ApplyDisplaySettings` (gScreens), `ProcessDmaQueue`,
   `CopyPalettesToVram`, `UploadBgLayers`, `ApplyOamAndFlushImageUploads`,
   `FlushSpriteImageUploads`, `ResetOamManagers`, `RunSceneLoopStep` (the
   key input), `CallUpdateChannelState` when the wireless session object
   exists, `UpdateLidState`, `UpdateTouchSamples` and
   `UpdateSoundVolumeFade`.

So the game logic of a frame runs before the VBlank and fills queues
(DMA, OAM, tilemaps, palettes); the hardware is written after it.

### The lid and the soft reset

`gLid` (0x021a2b3c, `LidHolder`, 0x20 bytes) is a `LidState` and two
`PMSleepCallbackInfo` records (they set and clear `screensOff` around
sleep). `UpdateLidState` runs once a frame. The lid bit is bit 15 of the
halfword at 0x027FFFA8. When the lid closes the game sleeps
(`PM_GoSleepMode` with the triggers cover open and card, after muting the
sound and waiting 10 ms), or, while `powerOffOnClose` or `blankOnClose` is
set, only turns the screens (and backlights) off and keeps running.

| Byte / bit | Field | Notes |
| --- | --- | --- |
| 0x00 | `sleepDelay` | frames until sleep after closing; -1 while the screens are only off |
| 0x04 | `screensOff` | |
| 0x05 bit 0 | `awake` | cleared on sleep or screens off |
| bit 1 | `opened` | set for the frame the lid opened |
| bit 2 | `canSuspend` | sleep is allowed; the soft reset needs it too |
| bit 3 | `powerOffOnClose` | turn the LCDs off instead of sleeping |
| bit 4 | `lcdOff` | |
| bit 5 | `blankOnClose` | turn screens and backlights off instead of sleeping |
| bit 6 | `muteSound` | |
| bit 7 | `pauseWhenOff` | skip the app's update while the screens are off; set at start |
| 0x06 / 0x07 | `topBacklight` / `bottomBacklight` | saved by `TurnScreensOffForLid` |

The soft reset is L + R + START + SELECT (0x30C) while `canSuspend` is set,
the screens are on and `app->resetEnabled` is set. It sets the master
brightness of both screens to -16, waits for the VBlank, stops DMA 0 and
1, applies the display settings, waits for the card work
(`IsLidOrWorkerIdle(gBackupDevice)`), and runs `ShutdownGameSystems` and
`InitGameSystems(app, 0)`: the game restarts in scene mode 0. It also sets
the byte at `gKeyInput + 0x78` (meaning unknown). Since `canSuspend` gates
the reset, it is *probably* cleared while the card is written; who clears
it was not checked.

## Tasks and the scene manager

### Task

`Task` (0x24 bytes, `ConstructTask`, vtable 0x020bfcc8) is the base of the
scene manager, the application, the scenes and the objects in update
lists. Classes that inherit it virtually find it through the virtual base
offset in word -3 of their vtable (`TASK_OF` in system.h).

| Offset | Field | Notes |
| --- | --- | --- |
| 0x04-0x10 | | cleared at construction; use unknown |
| 0x14 | `paused` | the frame update returns at once |
| 0x15 | `hidden` | the draw entry skips its draw slots |
| 0x18 | `time` | sum of the frame times |
| 0x1C | `frameTime` | the current frame's time |
| 0x20 | `frames` | number of updates |

There are two vtable layouts. A plain `Task` (the scene manager): 4 the
work of a frame, 5 the update (`UpdateTask`: store the frame time, call 4,
add it to `time`, count), 6 the draw work, 7 the draw entry (calls 6
unless `hidden`). A class with `Task` as a virtual base (CGameApp and the
scenes):

| Slot | Base function | Meaning |
| ---: | --- | --- |
| 0, 1 | | destructor, deleting destructor |
| 2 | | start (the scene's own; `InitGameStartup` for the app) |
| 3 | `CallVirtual08OnVectorItems` | |
| 4 | `CallVirtual08And0C` | enter: calls slots 2 and 3 |
| 5 | | the class's frame update |
| 6 / 7 | `UpdatePositivePriorityChildren` / `UpdateNonpositivePriorityChildren` | update the update list |
| 8 | `ComponentAdvanceAndUpdate` | update(frameTime): slots 6, 5, 7 unless paused |
| 9 | | the class's draw |
| 10 | `DispatchCollectionItems` | slot 7 of every list member, last to first |
| 11 | `CallVirtualUpdateIfActive` | draw entry: slots 10 and 9 unless hidden |
| 12 | | suspend |
| 13 | | resume |

This reconciles two numberings: [game_menus.md](game_menus.md#the-scene-manager)
lists the scene's own slots (2 start, 5 frame update, 9 draw, 12, 13),
while `UpdateSceneStack` calls the base slots 4 (enter) and 8 (update),
which then call 2 and 5.

### Update lists and pointer vectors

The update list at `+4` is a `PointerVector` `{data, size, capacity}` (MSL
`std::vector<T*>`). Its members have a vtable, an `expired` byte at 0x0C
and a priority at 0x10. `UpdatePositivePriorityChildren` and
`UpdateNonpositivePriorityChildren` call each member's slot 5 with the
group's frame time and delete and erase members marked expired. Both start
at the beginning of the list and stop at the first member of the other
sign, so for a given order only one of them does anything; how the lists
are ordered is not known. A null entry makes both loop forever.

`GetPointerVectorCapacity` is MSL growth (60% of capacity + 1, 50% above a
third of the maximum 0x3FFFFFFF). `AttachChildToVector_0200189c` is
push_back, then sets the child's parent (+8) and calls its slot 2.
`ErasePointerVectorItem` is erase(). `GetVectorReverseBegin`,
`MakeReverseIterator`, `DereferenceReverseIterator` and
`PostIncrementReverseIterator` (0x020017cc-0x02001840) are reverse
iterator helpers. `Alloc`, `AllocWithFlags` and `FreeHeapLocked` wrap the
heap.

### The scene manager

`SceneManager` (0xA8 bytes, a `Task`; `ConstructSceneManager`, vtable
0x020bfdd0) keeps a stack of scene modes.

| Offset | Field | Notes |
| --- | --- | --- |
| 0x00 | `task` | `task.frameTime` goes to the scene's update |
| 0x24 | `active` | the scene on top; null between scenes |
| 0x28 | `factory` | CGameSceneFactory |
| 0x2C | `suspended[8]` | scenes below the active one; null for a deleted one |
| 0x4C | `modes[8]` | their modes |
| 0x6C | `depth` | |
| 0x70 | `nextMode` | the mode a replace or push builds |
| 0x74 | `previousMode` | the mode of the scene that left or was suspended last |
| 0x78 | `rootMode` | the mode a reset builds |
| 0x7C | `parameters[8]` | handed to the scene the next pop brings back |
| 0x9C | `destination` | unwind pops down to this mode |
| 0xA0-0xA5 | `replace`, `push`, `pop`, `unwind`, `reset`, `keep` | request flags |

A request only sets a flag and a mode:

| Call | Address | Request |
| --- | --- | --- |
| `ReplaceSceneMode(manager, mode)` | 0x02002288 | replace |
| `RequestSceneMode(manager, mode)` | 0x02002298 | push; clears `keep` |
| `ReturnToPreviousScene(manager)` | 0x020022b0 | pop |
| `ResetSceneStack(manager)` | 0x020022bc | reset to `rootMode` |

`unwind` and `destination` are set by code outside this range. Once a
frame `UpdateSceneStack` (0x020022d0) acts:

- The active scene goes away first. On a push it is suspended (scene slot
  12), its mode is pushed, and it is kept (`keep`) or deleted; the
  factory is told (slot 2). On any other request it is deleted and the
  factory's slot 1 is told its mode. `previousMode` gets the mode.
- Reset: the suspended modes above the bottom one are told they left, and
  the scene of `rootMode` is built and entered.
- Push or replace: the scene of `nextMode` is built (`CreateSceneForMode`)
  and entered (slot 4).
- Pop (and unwind, which first leaves the suspended modes above the one
  equal to `destination`): the kept scene comes back with the pending
  `parameters`, or the top mode is built again; then slot 13 (resume).
- Last, the active scene's slot 8 runs with the frame time.

Since `RequestSceneMode` clears `keep`, every pushed scene in this game is
deleted and rebuilt when the stack pops back to it. Screens read
`previousMode` when they start to see where they came back from.

The manager sees a scene as: +0x10 `manager`, +0x14 `mode`, +0x18
`parameters[8]` (`SCENE_OBJECT_*_OFFSET`). `CreateSceneForMode`
(0x02002620) asks the factory to build it and fills these in.

### The factory and the scene modes

The factory is CGameSceneFactory (RTTI string 0x020c0bec, base
ISceneFactory 0x020c0bc8), a 4-byte object holding only its vtable
(0x020c0c20). `CreateSceneManager` (0x02027ff8) builds it and the manager
and stores the manager in `app->manager`.

| Slot | Function | Called when |
| ---: | --- | --- |
| 0 | `CreateScene` (0x02026e10) | build the scene of a mode: load its overlays (`LoadSceneOverlays`), allocate `SCENE_SIZE_*` bytes, construct |
| 1 | `LeaveSceneMode` (0x020273c0) | a scene left; mode 7 runs ov005's 0x021e0aa8 first, then slot 2 |
| 2 | `UnloadSceneOverlays` (0x0202740c) | a scene was suspended |
| 3 | `LoadSceneOverlaysAndInit` (0x020273f0) | a scene comes back (not read) |

The modes, the overlays they load and their screens are in
[game_menus.md](game_menus.md#scene-modes) and `enum SceneMode`
(scene_manager.h). Modes without a screen there:

- **Mode 0** is the root mode: the game starts in it and returns to it on
  a soft reset. Its scene is a 0x5C-byte object in the main binary
  (`ConstructSceneObject`, 0x020284c0) with vtables 0x020c0d74 and
  0x020c0dd0 next to the RTTI string "5CBoot": *probably* CBoot. No
  overlay.
- **Mode 8** is a 0x5C-byte object built in place with ov005's vtables
  (0x02206b34 / 0x02206b90). It loads no overlay, so ov005 must already
  be loaded.
- Mode 2 also resets the BG layers, palettes and the save data buffer.
  Mode 7 loads ov030 when ov005's 0x021e09b8 returns 0.

Overlay numbers are linker symbols (NitroSDK `FS_OVERLAY_ID`), linked as
`target_000000NN` and named `SDK_OVERLAY_ovNNN_ID` in scene_manager.h.

### The scene heap

`AllocateSceneMemory` and `FreeSceneMemory` use an NNS expanded heap
(pointer at 0x021a2b9c). Blocks of 0x4800 bytes or more alternate between
the bottom and the top of the heap (flag at 0x021a2b74); the minimum block
is 64 bytes; blocks outside the heap go to `FreeHeapLocked`. Both
variables are reached from the base of one bss block at 0x021a2b5c
(named `gCompanyDoor` after its first byte, used by ov004).

## Display settings and the DMA queue

### Display settings

`gScreens` (0x020c94f4, 0x268 bytes) holds the whole state of both
display engines. `ApplyDisplaySettings` (0x02003e9c) writes it to the
registers after each VBlank; `ResetScreenSettings` resets it. system.h
lays it out as `DisplaySettings`:

| Offset | Field | Notes |
| --- | --- | --- |
| 0x000 | `displayMode` | main engine graphics mode |
| 0x004 | `bgMode` | main BG mode 0-5 |
| 0x008 | `bg0Mode` | main BG0 2D or 3D |
| 0x00C | `main` | `DisplayScreen`, 0x124 bytes |
| 0x130 | `subBgMode` | |
| 0x134 | `sub` | `DisplayScreen` |
| 0x258 | `fill` | a pending DMA fill, run on channel 0 by `RunPendingDmaFill` |

`DisplayScreen`: 0x00 master brightness (-16 black to 16 white), 0x04
visible layers, 0x08 BG0/BG1 {screenSize, colorMode, screenBase,
charBase}, 0x28/0x40 BG2/BG3 {textSize, affineSize, extendedSize,
colorMode, screenBase, charBase}, 0x58 priority[4], 0x68 affine[2]
{matrix[4], centerX, centerY, x, y}, 0xA8 scroll[4][2], 0xC8
windows[2][4], 0xE8 planes[4] {layers, effect} (window 0, window 1, OBJ
window, outside), 0x108 windowEnable, 0x10C blendMode (0 none, 1 alpha, 2
brightness), 0x110 blend[5].

scene.h views the same block as `ScreenSettings[2]` with a stride of
0x128. That view is off by a word or two at the ends, which explains why
ov011 seems to write past its record. In that view `busy` (0x0C) is the
main master brightness (non-zero during fades; `CDisplayObjectFade`
writes it), `unknown14` is BG0's screen size, `unknown48` and `unknown60`
are BG2's and BG3's character bases (4 and 6 in play), and `unknown64` /
`unknown6C` are the BG0 and BG2 priorities.

### The DMA queue

`gDmaQueue` (0x020c88a4) holds up to 192 `DmaCommand`s queued during the
frame, the count at 0xC00. A command is a source address (or a fill
value), a target word (address:28, channel:2, always 3; wide:1 for 32-bit
units; fill:1), a size, and an `owned` heap block freed after the copy.
`QueueDmaCopy`, `QueueDmaFill` and `EnqueueDmaRequest` add commands;
`ProcessDmaQueue` runs them after the VBlank on channel 3, flushing the
data cache over source and destination first.

The helpers at 0x02002ac0-0x02002b4c take the queue but run the DMA at
once. Their names do not fit: `FlushAndStartDmaCopy` (0x02002ac0) is a
32-bit fill, `FlushAndDmaCopy` (0x02002b00) the copy and
`FlushAndStartDmaFill` (0x02002b4c) the 16-bit fill. A non-zero last
argument flushes the cache first.

### Touch input

`gTouchInput` (0x020c97d8, `TouchInput`) is a ring of the last 256 touch
samples (8 bytes: x, y and 4 bytes), updated once a frame by
`UpdateTouchSamples`; `newest` at 0x000 is the ring index. `unknown4` is
used as this frame's sample count minus one (the touch code looks at no
more than 120). `StartTouchPlayback` plays a recorded sequence instead:
`playing` 0x814, `playback` 0x81C, position 0x820, length 0x824, and
0x828 *probably* a loop flag. During playback `GetTouchHistoryEntry`
returns the recorded samples.

## Graphics layer

0x02008000-0x0200c000 is the layer under the display objects: VRAM
helpers, tilemaps, the sprite image, the OAM system and tagged text.

### VRAM targets

`GetGraphicsTileBase`, `GetBackgroundLayerIndex` and
`GetBackgroundMapAddress` take the `GRAPHICS_*` flags of canvas.h: 0x10
main or 0x20 sub engine, 0x04 BG or 0x08 OBJ, bits 0-1 the BG number. Code
that serves several targets clears the other bits (`GRAPHICS_ONLY_*`). An
engine bit alone means BG and OBJ.

- Main BG tiles are at 0x06000000 + the DISPCNT character base (64 KB
  units) + the BG's character base << 14 from `gScreens`; sub BG at
  0x06200000; main OBJ 0x06400000, sub OBJ 0x06600000.
- `ClearGraphicsVram` (0x02008154) asks GX which VRAM banks each target
  has and DMA-fills that many bytes with 0. Two table entries do not match
  the bank sizes (A|B gives 128 KB, B|D 384 KB).
- `UploadSpriteTilesToVram` queues a copy to each target's character base
  + offset; its 5th argument goes only with the first copy (*probably* a
  completion pointer).
- `LoadCharacterGraphicsFile` loads an NCGR file (optionally LZ) and
  copies its pixels with `FlushCopyGraphicsTiles`. Only the 1D mappings
  are uploaded.

### Tilemaps

The tilemap (`BgLayer` in scene.h, 0x14 bytes, `ConstructTilemap`, vtable
0x020bffec) is a RAM copy of a BG screen. `gBgLayers` holds eight, main
BG0-3 and sub BG0-3.

| Offset | Field | Notes |
| --- | --- | --- |
| 0x00 | vtable | |
| 0x04 | cells | heap buffer (`AllocTilemapBuffer`, `ReleaseTileBuffer`) |
| 0x08 | size | bytes, width * height * cell size |
| 0x0A / 0x0C | width / height | in cells |
| 0x0E | format | 1 affine (8-bit cells), else text (16-bit) |
| 0x10 | `visible` | copy the cells to the BG screen base every frame |

`visible` is really "upload every frame": `UploadBgLayers` (0x02009c10)
calls `UploadTilemapCells` on all eight layers from `RunSceneLoop`.
Scenes set it once.

- Cell layout (`GetTilemapCellAddress`): up to 32 wide, row by row; wider
  maps are 32-cell-wide blocks of full height, like the hardware's screen
  blocks.
- `AllocateTileBuffer` size codes 0-5: 16x16, 32x32, 32x64, 64x32, 64x64,
  128x128 (`enum TilemapSize`). `ResetBackgroundLayers` gives all eight
  layers format 0, 32x32, not uploaded.
- `CopyTilemapCells` copies into the cells in RAM, not VRAM.
  `FillTilemapCells` fills them by DMA.
- `FillTilemapSequence*` write consecutive tile numbers; the flip variants
  OR 0x400/0x800 and reverse the order.
- `DrawTiledWindow` reads the right edge column from `frame->height - 1`,
  which is right only for square frames (retail behavior).
- `SetTilemapCellPalette` sets bits 12-15 (text maps only).
- NSCR files: width and height in pixels, format 0 text, 1 affine, 2
  extended affine (`LoadScreenTilemap` treats 2 as text).

### Palettes

`PaletteBuffer` (scene.h) is a dynamic buffer: +4 colours, +8 size in
bytes (`AllocDynamicBuffer`). `LoadPaletteData` copies with byte offsets.
`CopyPalettesToVram` copies palette buffers 0-3 of `gPalettes` (seven
buffers) to the four palette RAM areas each frame.
`LightenPaletteColors` and `ScalePaletteColors` scale towards white or
black (32 keeps the colour, 0 gives white or black).

### Sprite images

`SpriteImage` (0xA4 bytes) is what every CSprite draws with (at sprite
+0xC8). It wraps a NitroSystem cell animation.

| Offset | Field | Notes |
| --- | --- | --- |
| 0x00 | cell | the cell when not animated; < 0 hides |
| 0x04 / 0x08 | x, y | fx32 |
| 0x0C / 0x10 | scaleX, scaleY | fx32 |
| 0x14 | rotation | sine table index >> 4 |
| 0x16 | priority | OAM manager priority |
| 0x17 | bit 0 affine, bit 1 double size | |
| 0x18 / 0x1C | cell bank / animation bank | animated when the bank is set |
| 0x20 | NNSG2dCellAnimation | |
| 0x78 | sequence | < 0 hides |
| 0x7C / 0x8C | matrix / inverse matrix | rotation and scale |
| 0x9C | attributes | added to OAM attribute 2 (tile, priority, palette) |
| 0x9E | attributes0 | bits 0-1 added to the size, 2-3 to the OBJ mode |
| 0xA0 | screenGap | *probably* the gap between the screens for an image on both |

`InitSpriteImage` initialises it. Each frame `BuildSpriteOamEntries`
makes the OAM entries (affine ones with the inverse matrix) and
`SubmitSpriteOamEntries` enters them in the extended OAM manager. With
target bits 0x30 both set the image is drawn on both engines
(`ComputeSpriteAffinePosition`; POWCNT1 bit 15 picks which is on top).

### The OAM system

`gOamSystem` (0x021a0b70, 0x1BE4 bytes): two NNSG2dOamManagers (main,
sub), two extended managers, their chunk, order and affine buffers, the
entry counts (0x1B98) and a queue of up to 4 character uploads (0x1BA0).
`InitOamSystem` sets it up; its callbacks (`GetMainOamCapacity` ...
`AddSubAffineEntry`, 0x0200b438-0x0200b4d8) forward to the base manager
of the same engine. After the VBlank `ApplyOamAndFlushImageUploads`
writes the managers to OAM and runs the upload queue, and
`ResetOamManagers` clears them. `QueueObjCharFile` / `QueueObjCharData`
queue NCGR data (a full queue drops the request and leaks the file);
`LoadObjCharFile` uploads at once.

### Tagged text

A tag is 0x1A, a length (counting the 0x1A), a group and arguments. Group
0xFE is a marker (argument 0 is its number; `CopyTextUntilMarker`,
`HasTextMarker`). Group 0xFF with argument 0 0 carries a colour code in
argument 2. Groups 1 and 2 have a 16-bit argument. Tag callbacks get an
NNSG2dTagCallbackInfo (`TextTagInfo`) and move its text past the tag.

| Callback | Colour codes | Other groups |
| --- | --- | --- |
| `HandleTextColorModeTag` (0x0200b8a0) | 0-7 -> 1, 2, 9-14 | group 1: modes 0, 1, 18 (flag 0), 4 (flag 1) |
| `HandleTextColorTag` (0x0200b9d8) | 0, 2, 3, 4 -> 2, 5, 8, 11 | |
| `HandleTextColorWidthTag` (0x0200bd84) | 0-6 -> 1, 13, 5, 8, 9, 11, 3 | group 2: mode, value, width of the rest (*probably* alignment) |
| `SkipTextControlCode` (0x0200ba60) | | skips tags only |

`MeasureTextLine` and `CountTextLines` measure per line.
`DrawOrientedTaggedText` takes the direction from the font's glyph flags,
*probably* the font rotation.

## Display objects

Every button, sprite, list and window of the game is a CDisplayObject. A
CDisplayObjectContainer keeps a vector of children that it ticks,
touches, updates, lays out, draws and hit-tests. The class code is at
0x0200c000-0x02013000. scene.h (`SceneWidget`, `SceneList`,
`SceneSprite`) and menu_ui.h (`MenuWidget`, `MenuList`, `MenuSprite`)
have partial views of the same classes; display.h is the full one.

### Classes

| Class (RTTI name) | typeinfo | vtable | Size | Constructor | Type |
| --- | --- | --- | --- | --- | --- |
| `14CDisplayObject` | 020c0544 | 020c06dc | 0xC8 | `ConstructDisplayObject` / `ConstructDisplayObjectB` | `DisplayObject` |
| `23CDisplayObjectContainer` | 020c0558 | 020c085c | 0xD8 | 0x0200fe84 / 0x0200feb4 | `DisplayContainer` |
| `7CSprite` | 020c0588 | 020c0694 | 0x170 | `ConstructSprite` / `ConstructSpriteB` | `DisplaySpriteControl` |
| `14CDisplayButton` (CSprite) | 020c0594 | 020c0724 | 0x174 | `ConstructDisplayButton` | `DisplayButton` |
| `10CSpriteEx2` (CSprite) | 020c05a0 | 020c076c | >= 0x18C | `ConstructSpriteEx2` | none yet |
| `18CDisplayObjectFade` | 020c0570 | 020c064c | 0xDC *probably* | `ConstructDisplayFade` | `DisplayFade` |
| `21CRadioButtonContainer` (container) | 020c057c | 020c0808 | 0xE8 | `ConstructRadioButtonContainer` | `DisplayRadioGroup` |
| `14CActiveMessage` (container) | 020c0564 | 020c07b4 | >= 0xDC | not found | `DisplayMessage` |
| `11CBitmapData` (base `4CChr`) | 020c08bc | 020c08e0 | 0x80 | `ConstructBitmapData` | `CanvasBitmap` |

The sprite type is `DisplaySpriteControl` because microgame_engine.h
already has a `DisplaySprite`. The typeinfo at 0x020c054c is the name
string "7CSprite", not CSprite's typeinfo (0x020c0588). `4CChr` is the
`CanvasSurface` class. `GraphicsButtonGroup` (graphics_editor.h) is a
CRadioButtonContainer, and `GraphicsCanvas` and the editors' objects
built with `ConstructBitmapData` (formerly ConstructMenuWidget) are
CBitmapData.

### Vtable slots

`enum DisplaySlot` and `DisplayMethods` in display.h:

| Slot | Name | CDisplayObject | Container |
| ---: | --- | --- | --- |
| 2 | RESET | `ResetDisplayObject` | same |
| 3 | (frame) | `RunDisplayObjectFrame`: TICK(delta), TOUCH(0, 0), UPDATE, LAYOUT | same |
| 4 | TICK(delta) | `TickDisplayObject`: timer += delta while running, then ANIMATE | `TickDisplayContainer` |
| 5 | TOUCH(handled, blocked) | `IsChildWidgetTouchable` | `ProcessContainerTouch` |
| 6 | UPDATE | `UpdateWidgetIfVisible` | `UpdateWidgetChildren` |
| 7 | LAYOUT | `UpdateWidgetAbsolutePosition`: screen = parent screen + x + motion x | `UpdateContainerPositions` |
| 8 | DRAW | nothing (sprite: `SyncSpriteAffinePosition`) | `DrawWidgetChildren` |
| 9 | RELEASE | `CallVirtual08B` (RESET) | `ReleaseContainer`: release children, remove all |
| 10 | CONTAINS(x, y) | `DisplayObjectContains` | same |
| 11 | TOUCHED | `IsTouchOnDisplayObject`: touch down and CONTAINS | same |
| 12 | TOUCHED for history entry | `IsTouchHistoryOnDisplayObject` | same |
| 13 | ANIMATE | `AdvanceAnimationIfActive` (sprite: `AnimateSprite`) | same |
| 14 | APPLY_LAYOUT(record, receiver) | `ApplyDisplayLayout` (sprite: `ApplySpriteLayoutRecord`) | same |
| 15 | FIND_HIT(x, y) | `FindHitWidget` (refuses `passTouch` objects) | `FindHitChildWidget` |
| 16-18 | containers | | `RemoveDisplayChild`, `RemoveWidgetAt`, `RemoveAllDisplayChildren` |

Overrides of TICK: CDisplayObjectFade `UpdateDisplayFade`, CSpriteEx2
`AdvanceWidgetMotion`, CActiveMessage `ApplyWidgetWaveOffsets`.
CActiveMessage's slots 17 and 18 delete the children
(`DeleteWidgetAt`, `DeleteAllMessageChildren`).

### CDisplayObject fields

| Offset | Field | Notes |
| --- | --- | --- |
| 0x04 | layout | its record of a layout table |
| 0x08 | parent | |
| 0x0C | timer | 20.12 |
| 0x10 / 0x12 | screenX / screenY | computed by LAYOUT |
| 0x14 / 0x16 | x / y | |
| 0x18 | order | sort key of the parent's children |
| 0x1A / 0x1C | touchWidth / touchHeight | half sizes |
| 0x1E | touchIndex | touch history entry |
| 0x1F bits 0-5 | repeatTimer | |
| 0x20 | flags | see below |
| 0x21 | flags21 | see below |
| 0x22 / 0x23 | repeatDelay / repeatInterval | bits 0-4 |
| 0x24 | motion | `WidgetMotion`, 0x2C bytes |
| 0x50-0x56 | pressScreenX/Y, pressTouchX/Y | where the object was and where the pen was when it went down |
| 0x58 | receiver | the object the callbacks run on |
| 0x5C-0xBB | twelve callbacks | member-function pointers, below |
| 0xBC | id | |
| 0xC0 | sound handle | |

Flags (0x20, read with bit-field loads): bits 0-2 the touch shape, bit 3
`visible`, bit 4 `running` (TICK advances the timer), bit 5 `enabled`
(update and touch, children too), bit 6 `passTouch` (a touched object with
a press callback does not block its children; CRadioButtonContainer sets
it), bit 7 `locked` (no touch; a container stops its touch pass and hit
test). display.h still has bits 0-2 as three 1-bit fields; code that
writes the shape uses `WIDGET_TOUCH_BITS`.

flags21 (0x21): bit 0 `blocksTouch` (the pass counts the touch as handled
when this child takes part: the fade and the prompt list set it), bit 1
(when clear, an already handled touch is ignored and `touchPending` stays
set), bit 2 `touchPending`, bit 3 (walk every touch history entry of the
frame, oldest first, instead of the newest sample), bit 4 `inside`, bit 5
`touching`, bit 6 `held`. Who sets bits 1 and 3 is not known.

The motion's flag byte (0x40 = motion + 0x1C): bit 0 shown (tested with
`visible` wherever an object is drawn, updated or touched), bit 1 locked,
bit 2 playOnce, bit 3 at start, bit 4 at end, bit 5 looped.

### The touch pass

The touch shape (flags bits 0-2, `enum WidgetTouchShape`): 0 none, 1
rectangle [-w, w) x [-h, h), 2 ellipse over pixel centres, 3 rectangle
inclusive, 4 ellipse inclusive, other values always inside.

TOUCH of a plain object (`IsChildWidgetTouchable`) needs enabled, a
receiver, visible and shown, not locked (flags bit 7 or motion bit 1),
then runs `UpdateWidgetTouchButtonState`. The container's pass
(`ProcessContainerTouch`): handled |= its own touch; blocked |= (touched
and not locked and has a press callback and not `passTouch`); every child
gets `touchPending`; then, while visible and shown, each visible and shown
child from the last: handled |= the child's pass | `blocksTouch`;
blocked |= child touched and not locked and has a press callback and the
container is not `passTouch`. A locked container stops.

Update, layout, touch and hit test walk the children backwards; draw walks
forwards. With `sortChildren` (0xD4) the touch pass and hit test first
sort the children by `order`, descending (`ComparePriorityGreater`, MSL
`std::sort`), so the lowest order is touched first and drawn last.

### Touch callbacks

`UpdateButton` (0x0200ea68) is the state machine; it gets the object, pen
down, inside, pressed, released, moved and handled.

| Slot | Offset | When |
| --- | --- | --- |
| step | 0x5C | every UPDATE while enabled (`InvokeWidgetCallback`) |
| tap | 0x64 | pen goes up on it after pressing it |
| press | 0x6C | pen goes down on it; handled unless `passTouch` |
| release | 0x74 | pen goes up anywhere |
| leave | 0x7C | pen slides off it |
| slide onto | 0x84 | pen slides onto it |
| move on | 0x8C | pen moves while on it (or just left it) |
| move elsewhere | 0x94 | pen moves elsewhere |
| hold repeat | 0x9C | held on it: `repeatDelay` frames after the press, then every `repeatInterval` |
| event | 0xA4 | per event keyframe passed (motion) |
| at start | 0xAC | a reversed motion reached its start |
| done | 0xB4 | a forward motion reached its end |

display.h names the slots `callback64`, `press`, `release`, `leave`,
`callback84`, `hold8C`, `hold94`, `callback9C`, `callbackA4`,
`callbackAC` and `done`. They are `SceneCallback` unions; C++ sources call
them through a file-local member-pointer type.

### Layout records

`DisplayLayout` (0x40 bytes; `MenuLayout` in menu_ui.h) is one row of a
screen's layout table. `ApplyDisplayLayout` (0x0200e4c8) sets: layout =
record, motion offset 0, x and y from +2/+4, touch size from the bytes
+6/+7, receiver, and the callbacks 0x64 from +0x38, 0x6C from +0x18, 0x74
from +0x20, 0x7C from +0x28, 0x84 from +0x30. `ApplySpriteLayoutRecord`
adds the VRAM target (byte +0 | OBJ) and the animation (animations[0] +
`animationBase`).

### Motion and keyframes

Each object has a `WidgetMotion` at 0x24 (0x2C bytes), a keyframe
animation of its offset and its sprite animation. The stepping function
is `AdvanceKeyframes` (0x0200cdc4, not matched).

| Offset | Field | Notes |
| --- | --- | --- |
| 0x00 | time | 20.12 frames; advanced by delta * speed |
| 0x04 | keyframeTime | time since the current keyframe |
| 0x08 | control | bit 0 reverse, bit 1 loop, bit 2 paused |
| 0x0A | loopStart | added on a forward wrap |
| 0x0C | speed | 0x1000 |
| 0x10 | keyframe | current index; -2 before the first step (object 0x34) |
| 0x12 | animation | the keyframe's animation (object 0x36) |
| 0x14 / 0x16 | x, y offset | interpolated with the earlier keyframe's curve; LAYOUT adds them |
| 0x18 | events | event keyframes passed this step |
| 0x1A | sound | of the keyframe reached this step, else -1 |
| 0x1C | state | the flag byte above |
| 0x20 | keyframes | vector {data, count, capacity} |

A keyframe is 12 bytes: u16 time (frames), animation (-1 none), x, y,
sound (-1 none), u8 curve, u8 flags (1 shown, 2 locked, 4 playOnce, 8
event). `PushAnimationKeyframe` adds one (and sets the offset with the
first); `PushMotionKeyframe` and `PushShownMotionKeyframe` add one with
sound -1.

`RunMotionCallbacks` plays the keyframe sounds and runs the event
callback; `NotifyMotionAtStart` and `NotifyMotionAtEnd` run the at-start
and done callbacks. `SetMotionReverse` sets the direction and, when the
motion is already at that end, runs its callback at once;
`PlayMotionWithCallback` stores the callback first. `RewindMotion`,
`JumpMotionToStart`, `JumpMotionToEnd` and `ClearMotion` (rewind and empty
the keyframes) control it.

Builders the menus use:

- `SetMotionBob`: a looping vertical bob, 32 frames.
- `SetMotionShake`: a shake every 2 frames along the diagonals of
  `gShakeOffsets`.
- `MoveDisplayObjectBy`, `StartWidgetMotionToPosition`: move x, y into the
  motion offset and add a move.
- `StartMotionDelay`: a still motion of n frames.
- `SetSlideOutMotion`: slide (x0, y0) to (x1, y1) over frames 1-8, hidden
  after 8; `SetDiagonalSlideOutMotion` the same to (-d, d).
- `SetSlideOutMotion`, `StartWidgetMotionSequence` and
  `StartWidgetMotionAnimated` set reverse, so the object waits at its first
  keyframe until it is played forward.

`SetMotionOffset` (0x0200e560) sets the motion offset, not x and y.

### Curves

`EvaluateAnimationCurve` (0x0200cb10), `enum MotionCurve`: 0 hold, 1
linear, 2 quadratic ease-in, 3 cubic ease-in, 4 and 5 the same mirrored
(ease-out), 6 a cosine wobble settling on the end value
(`InterpolateCosineEnvelope`), 7 the same with a squared phase, 8 an
overshoot 3u^3 + 2u^2 + 1 (`EvaluateCubicCurve`), 9
`EvaluateFloatCurveSegment` (not read), 10 bounce-out (floats), 11 and 12
ease-in-out (their second half measures from 0, so they are right only for
a start of 0).

### Sprites and the other classes

- **CSprite** (`DisplaySpriteControl`): 0xC8 the `SpriteImage`, 0x164 OAM
  attribute 2 (`SetSpriteAnimParams` writes the character name), 0x16C
  target (default 0x18 main OBJ), 0x16E `animationBase`.
  `SetEntryAnimation(sprite, state, offset)` shows the layout's
  animations[state] + base + offset. `SetSpritePulse` (CSprite only, by
  `__dynamic_cast`) sets the OAM priority and can start a scale pulse
  (`UpdateSpritePulse`: 1.0 to 1.5 over 16 frames, back to 1.375 by 24,
  period 32). `ShowHeldSpritePressed` / `ShowHeldSpriteNormal` are
  callbacks that show a state with offset 1 or 0 while held.
- **CSpriteEx2**: seven more words at 0x170-0x188; TICK is
  `AdvanceWidgetMotion`.
- **CRadioButtonContainer** (`DisplayRadioGroup`): 0xD6 selected, 0xD8
  previous, 0xDA needsPress, 0xDB pressed, 0xDC handler receiver, 0xE0
  onChange. Buttons are CDisplayButtons that select themselves on press
  (`OnRadioButtonPressed`); state 0 selected, 1 not
  (`ResetRadioButtons`, `SelectRadioButton`). Callback table
  `gRadioButtonHandlers` (0x020c050c).
- **CDisplayObjectFade** (`DisplayFade`): 0xC8 screens (0x10 main, 0x20
  sub), 0xCC mode (1 in: +-16 to 0 then hide; 2 out: 0 to +-16), 0xD0
  duration, 0xD4 hold, 0xD8 toBlack. It writes the master brightness of
  each screen, then after duration + hold frames sets mode 0 and calls
  `done`. `StartDisplayFade` starts it.
- **CActiveMessage** (`DisplayMessage`): `BuildTextGlyphs` makes one
  CSprite per UTF-8 character, draws the character into a temporary
  surface with NitroSystem's text canvas, copies it to OBJ VRAM and
  places the characters left to right (halign 1 and 2: right, centre).
  Effect 1 (0xD8) is a wave: `ApplyWidgetWaveOffsets` sets each
  character's offset from `gMessageWaveOffsets` (16 {x, y}), two steps
  apart.

### Message text and banks

`MessageText` (0x4C; `MenuTextBuffer` in menu_ui.h): source 0x00, text
0x04 (a 4096-byte heap copy), args[17] 0x08 (`SetMessageArg`).
`ExpandTextMarkers` copies a message and replaces marker n by args[n]
(dropped when unset); `BuildTextPrefix` copies only the first n
characters (tags do not count).

`gMessageBank` (0x021a2760, `MessageBank`, 0x3D0) holds four 61-entry
tables: INF1 info, entry offsets, DAT1 strings and the loaded files.
`LoadMessageBank(bank)` calls `LoadTwoResources("Data")` (*probably* sets
the directory), frees the old file and loads bank file
`gMessageBankFileNames[bank]` (BMG). The 61 files are MesgCommonW,
MesgMainMenuW/B, MesgStudioW/B, MesgShopW/B, MesgCenterW, MesgCompanyW,
MesgShipW, MesgGTHW/B, MesgRTHW/B, MesgGTGEW/B, MesgGTOEW/B, MesgGTSEW/B,
MesgGTCEW/B, MesgRTEW/B, MesgFactoryW, MesgEventW, MesgMTHW/B, MesgShipB,
MesgGName, MesgRName, MesgMName, MesgBCode, MesgBrowser, MesgHouseW,
MesgEvent00-04, 10-14, 20-24, 30, 60, MesgGTBW/B, MesgCName, MesgBName,
MesgGPOb, MesgOData, MesgStaff, MesgEventDemo and MesgTitle.

`GetMessageString(banks, id)` takes id = bank << 16 | index; it returns 0
when the bank is not loaded and does not check the index.
`ReloadMessageBank` frees all banks and loads bank 0. `CopyUppercaseMessage`
capitalises a-z and a few accented letters; for U+0153 (oe) it makes
U+0143, *probably* a bug.

## Canvas drawing

### CBitmapData and brushes

`CanvasBitmap` (CBitmapData, 0x80 bytes) is a `CanvasSurface` plus 0x28
`brush`, 0x2C `tool` (the state of the shape being drawn), 0x64
`buffers[4]` (heap buffers freed by the destructor), 0x78 `fillColor` (the
blank colour of the clear effects) and 0x7C a byte. 0x74 is unknown.

`CanvasBrush` is {mask, pattern, width, height}: mask 0 skips a pixel,
pattern colour 0 skips, a null pattern means the pen colour. The pattern
repeats from the clip rectangle's corner: column (x + clipLeft) % width,
row (y + clipTop) % height. `StampCanvasBrush` centres the brush on (x,
y); `SprayCanvasBrush` draws each allowed pixel with probability 1/16;
`DrawPatternPixel` draws one pattern pixel. `BlitCanvasBrush` draws the
pattern as an image (*probably* stamps and the lifted selection);
`SampleCanvasBrush` reads a brush-sized block back.
`GetCanvasPixelAddress` computes 4-bit addresses inline and calls
`Get8bppTiledPixelAddress` for 8-bit ones.

### Lines

`DrawCanvasLine`, `DrawCanvasPatternLine` and `DrawCanvasBrushLine` are
one Bresenham walk with `SetCanvasPixel`, `DrawPatternPixel` or
`StampCanvasBrush` at each point. `DrawDashedCanvasLine` alternates two
colours every 4 pixels with a counter shared between calls;
`DrawDashedCanvasRectangle` passes it to its four sides (*probably* the
selection outline). `FillCanvasRectangle` fills at once, one line a row.

### Shapes stepped per frame

The graphics editor draws shapes progressively. A setup function writes
`CanvasBitmap.tool`; then ov017's step routine calls a step function each
frame until it returns 1.

| Setup | Step | ov017 step | Shape |
| --- | --- | --- | --- |
| `InitCanvasBrushLine` | `StepCanvasBrushLine` | `ApplyCanvasToolStep_BrushLine` | brush line, 2 points a frame |
| `InitCanvasBrushOutline` | `StepCanvasBrushOutline` | `ApplyCanvasBrushOutlineStep` | rectangle outline, two paths from one corner |
| `InitCanvasPatternRectangle` | `StepCanvasPatternLineRow` | `ApplyCanvasToolStep_PatternLine` | pattern-filled rectangle, a row a frame |
| `InitCanvasFilledRectangle` | `StepCanvasLineFillRow` | `ApplyCanvasToolStep_LineFill` | colour-filled rectangle, a row a frame |
| `InitCanvasEllipse` | `StepBrushEllipse` / `StepInsetBrushEllipse` | `ApplyCanvasBrushEllipseStep` / `ApplyCanvasInsetEllipseStep` | ellipse outline, 8 points a step |
| `InitCanvasPatternEllipse` | `StepFilledPatternEllipse` | `ApplyCanvasFilledEllipseStep` | pattern-filled ellipse, 4 spans a step |
| (ov017) | `FloodFillStep` | `ApplyCanvasFloodFillStep` | flood fill |

The ellipses use the midpoint circle on the longer radius and scale the
other axis. The inset ellipse draws its left and top halves one pixel
further in (*probably* one pixel smaller on those sides). The tool state
is a union in canvas.h: `shape` (x, y, end, step, size, colour at 0x60),
`ellipse` and `effect`.

### The clear effects

The animated canvas clears of the graphics editor
([graphics_editor.md](graphics_editor.md#canvas-clear-effects)). Each
frees the old buffers, stores the blank colour in `fillColor`, measures
the clip rectangle and allocates `buffers`:

- **Spin** (`InitCanvasEffectBuffers`, `StepCanvasSpinEffect`,
  `DrawCanvasSpinEffectBand`): two copies of the pixels and an effect
  table file. The angle grows by `angleStep` each frame; the scale grows
  slowly below 2 pi, faster above, faster again above 4 pi; at 6 pi the
  canvas is filled and the buffers freed. The look is a guess.
- **Scatter** (`InitCanvasDisplacementField`, `StepCanvasScatterEffect`,
  `DrawCanvasScatterBand`): a table of {x, y} offsets per distance from
  the centre (with random terms); each pixel of the top-left quarter and
  its three mirror images move outward by table * ((frame * 3/4)^2 +
  distance^2); ends after 60 frames. *Probably* the picture scattering
  outwards.
- **Burst** (`InitCanvasBurstEffect`, `UpdateBurstParticleTool`,
  0x020164bc): two zeroed word tables of max(width / 16, 1) * 8 entries.
  Not looked at further.

### Tile layers

`CanvasTileLayer` (0xC bytes; `GraphicsTileLayer` and `MakerTileLayer`
are the same type) is {surface, VRAM target, first tile}. `InitTileLayer`
empties it (target main BG0), `SetTileLayer` sets it, `UploadTileLayer`
copies the surface to VRAM (both engines when both bits are set),
`GetSpriteTileOffsetForEngine` does the same through the DMA queue, and
`MapTileLayerToBg` writes a BG tilemap of consecutive tiles.
`GetTileLayerVramOffset` gives the byte offset of the first tile (OBJ: the
engine's 1D boundary, 32-256 bytes; BG: 32 or 64 by format; 0 for 2D OBJ
mapping).

## The help text line

`SceneBase.helpText` (`SceneHelpText`, scene.h) is the scrolling help line
of the shop, the Super MakerMatic and the makers. The text is drawn into a
512-pixel-wide BG one character at a time, just before it scrolls in
(`FillHelpTextAhead`: until `penX` is past scroll + 288).
`DrawNextHelpTextCharacter` clears a 32-pixel column at the pen and draws
the next UTF-8 character; a tag 0x1A + a byte changes the colour
(`MeasureMessageGlyph`). After the end come 12 blank columns, then
`finished`, and the text starts over. `ScrollHelpText` writes scroll /
4096 to the BG's scroll in `gScreens`. While `changed` (0x50) is clear and
`finished` is set, drawing stops and the next text (`nextText`) is taken:
`changed` reads as "no new text waiting".

| Offset | Field |
| --- | --- |
| 0x00 | target |
| 0x04 | font |
| 0x08 / 0x20 | charCanvas / textCanvas |
| 0x30 | scroll |
| 0x34 | penX |
| 0x38 | color |
| 0x3C | speed |
| 0x40 / 0x44 | text / nextText |
| 0x48 | textIndex |
| 0x4C | heightTiles |
| 0x50 / 0x51 | changed / finished |

`SetupHelpTextLayer` keeps the first call's top row in a function static
(`gHelpTextTopRow`, guard `gHelpTextTopRowGuard`): later calls with
another row still use the first one.

## The microphone and pitch detector

The microphone is class `4CMic` (name string 0x020c08ec, typeinfo
0x020c08f4, vtable 0x020c0904; `ConstructMic`, `DestructMic`,
`DeleteMic`). There is no header type yet; the sources use local structs
(`Mic`, `PitchDetector`, `NoteTracker`).

| Offset | Field |
| --- | --- |
| 0x04 / 0x08 | ring buffer and its size (32-byte multiple) |
| 0x0C | a value sent with PM PXI command 0x11 when it changes (`SetMicAmpSetting`), *probably* the amplifier gain |
| 0x10-0x28 | NitroSDK MICAutoParam {type, buffer, size, rate, loop 1, callback 0, arg 0} |
| 0x2C bit 0 | sampling started |
| 0x30 | pitch detector, 0xFA4 bytes |
| 0xFB8 / 0xFBC | detected note / cents |
| 0xFD4 | note tracker, 0x5C bytes |
| 0x1030 | frame counter |
| 0x1034 bit 0 | enabled |

`InitMicSampling`, `StartMicSampling` (`MIC_StartAutoSampling`) and
`StopMicSampling` drive the SDK. `ReadMicSamples` copies the newest bytes
ending at `MIC_GetLastSamplingAddress` out of the ring and subtracts their
average (signed 12-bit samples only).

`DetectPitch` needs sound from the first to the last quarter of 256
samples. It windows them (Hamming), runs an FFT, normalises by the peak,
takes the strongest bin of the first run above the threshold, refines it
by the centre of mass of 5 bins, computes frequency = centroid * 4000 /
256 Hz (so *probably* 4 kHz sampling) and looks it up in
`gMidiNoteFrequencies` (u16 Hz per MIDI note 0-127) for the note and
cents. Detector fields (CMic offsets): Hamming window 0x1B4, FFT 0x5B4,
magnitudes 0xDB4, frequency 0xFB4, note 0xFB8, cents 0xFBC, peak 0xFC0,
bin 0xFC4, centroid 0xFC8, thresholds 0xFCC / 0xFD0.

The note tracker smooths the notes: each frame `PushTrackedNote` pushes
the note into a ring of 32 (0xFE0) and `EstimateMode` (the most common of
the last 8, with +-1 tolerance) into a second ring (0x1008);
`ReadTrackedNote` reads the newest estimate as the current note.
`UpdateMicPitchLevel` reads no pitch in the first 34 frames and reads
samples 512 bytes at a time. *Probably* the hum input of the music
editor's microphone tool ([music_editor.md](music_editor.md#note-editor)).

## Save storage

### NAND on the game card

WarioWare D.I.Y. saves to NAND memory on the game card. The driver at
0x02002c04-0x02003acc sends card commands through the card registers and
keeps its state in `gCardNand` (0x020c94a8, `CardNandState`, 0x4C bytes).

| Offset | Field | Notes |
| --- | --- | --- |
| 0x00 | romEnd | header halfword 0x94 in 128 KB units |
| 0x04 | saveStart | header halfword 0x96 in 128 KB units; added to every offset |
| 0x08 | readAddress | of the open read |
| 0x10 | id[4] | words 6-9 of the 0x94 reply (`ReadCardNandId`) |
| 0x20 | capacity | 128 KB << header byte 0x14, minus 6 MB after the check |
| 0x24 | saveSize | capacity - saveStart |
| 0x28 | error | |
| 0x2C / 0x30 | statusBits / status | the last status byte |
| 0x38 | progress | running count sent with 0x85 |
| 0x3C | readOpen | |
| 0x40 / 0x44 | romControl / commandFlags | from header word 0x60 |
| 0x48 | timeout | 20 |

`ReadCardHeaderMemoryInfo` reads the layout from the header copy at
0x027FFE00; `CheckCardNandLayout` checks it.

| Command | Use |
| --- | --- |
| 0x81 | program: 4 x 512 bytes to the same address |
| 0x82 | after programming; status bit 0 = retry, 3 tries |
| 0x84 | end of a write |
| 0x85 | start of a page write, with the running count |
| 0x8B | end an open read (`CloseCardRead`) |
| 0x94 | read the ID |
| 0xB2 | set the read address (128 KB block) |
| 0xB5 | recovery (`RetryCardCommandB5`; not tried after an error with bit 7) |
| 0xB7 | read 512 bytes |
| 0xD6 | status: bit 5 ready, bit 7 error, bit 4 required after 0x85 |

Errors: 1 bad arguments, 2 bad layout, 4 no ID, 5 gave up; 0x82-0x8E the
failing step (0x84 no ready status, 0x87 0x85 not sent, 0x88 0x84 failed,
0x89 program data not sent, 0x8B status bit 4 missing, 0x8C 0x82 failed or
retries out, 0x8E close failed); 0x95 0xB5 not sent. `WriteCardData`
writes; the read path is `ReadCardWithRetry` (0x02003928, not matched).

### The backup device

`gBackupDevice` (0x0219f920, `BackupDevice`) serialises the game's use of
the save chip from the main thread and a worker thread (the Start*Thread
functions at 0x02006ec8-0x020074dc).

| Offset | Field |
| --- | --- |
| 0x0C | the worker OSThread (id at 0x78) |
| 0x10CC | lockId (`OS_GetLockID`) |
| 0x10D0 | ready: the card header layout is good; else every call fails |
| 0x10D1 | busy: a worker request runs |
| 0x10D4 | OSMutex |

`AcquireDeviceLock` takes the card bus lock: a thread of priority 19 or
lower polls `OS_TryLockCard` with 5 ms sleeps, others block in
`OS_LockCard`. The mutex is held around each whole read or write.
`RetryCardOperation` tries up to 16 0xB5 recoveries. `ReadBackupData`,
`ClearBackupData` (zero-fill) and `WriteBackupData` stage partial
2 KB pages in `gCardSectorBuffer` (0x0219f120). The clear and the write
stage a partial first page from `buffer + 0x800 - (pos % 0x800)` instead
of `buffer + pos % 0x800`; this looks like a bug in the game (it matters
only for unaligned writes).

## Sound system and stream effects

`gSound` (0x020ca010, `SoundSystem`, 0xD50F8 bytes):

| Offset | Field | Notes |
| --- | --- | --- |
| 0x00000 | heapArea | 0xD4000 bytes, the sound heap |
| 0xD4000 | blocks[2] | two 100 KB blocks (`AllocSoundHeaps`) |
| 0xD5028 | streamThread | |
| 0xD502C | effectBuffer | effect work area or noise file |
| 0xD5030 / 0xD5034 | heap / heaps[2] | |
| 0xD503C | archive | "/Sound/DSMIO_NTR_Sound_US.sdat" |
| 0xD50D2 | musicStarted | |
| 0xD50D3 | fadingOut | |
| 0xD50D4 | volume | 0-127, 4 a frame towards the target (`UpdateSoundVolumeFade`) |
| 0xD50D8 | minVolume | where the fade-out stops |
| 0xD50E0 | musicHandle | |
| 0xD50E8 | effect | stream effect state {counter, level, samples, rate} |

Stream effects (table 0x020b7508, chosen by `SetStreamEffect`; callback
arguments left, right, bytes, skip, arg):

| Effect | Function | What |
| ---: | --- | --- |
| 0 | 0x0200626c | 32 KB work area; not matched |
| 1 | `StreamEffectWave` | volume follows a triangle wave |
| 2 | `StreamEffectPulse` | volume drops every other period |
| 3 | `StreamEffectNoise` | mixes in /Sound/NoiseData1_32k.bin |
| 4 | `StreamEffectDistort` | gain, clipping and NoiseData2_Grange_32k |
| 5 | 0x0200681c | 32 KB work area; not matched |

These are *probably* the voice effects of the microphone recording.
`PlayMusicOnce` plays the music once, only while the byte at
0x0219f010 + 0xD0 is set (*probably* a music option).
`InitSoundStreamHeapAndThread` calls 0x0208beb4 (named
`ShutdownSoundSystem`) first; the name is *probably* wrong (NNS_SndInit?).

## Local wireless

0x02018578-0x02020120 is the local wireless layer the Center (ov005) uses
to exchange data with other DS systems, and that `RunSceneLoop` updates
(`CallUpdateChannelState`). It is one original source file: every check
failure calls `MpAssertFailed` (0x0201856c; it hangs) with a source line
number, and the numbers rise with the addresses.

Peers are numbered by their wireless AID: 0 is the parent, 1-15 children.
A handle moves a block of bytes to or from one peer in packets of
`packetSize` bytes, grouped in windows of `windowSize` packets. System
handles carry 24-byte records (control messages) between the managers of
the two sides; simple handles carry the caller's own buffer.

### Classes

| Class | vtable | Constructor | Size | Type |
| --- | --- | --- | --- | --- |
| CMpMgr (session) | 020c09d8 | `ConstructMpMgr` | 0x23D4 | `MpMgr` |
| CMpSRMgr | 020c09b8 | `ConstructMpSRMgr` | 0x1718 | `MpSRMgr` (CMpMgr + 0x38) |
| IMpSRHandle | 020c0a28 | `ConstructMpSRHandle` | 0x28 | `MpSRHandle` |
| IMpSendHandle | 020c0b0c | `ConstructMpSendHandle` | 0x44 | `MpSendHandle` |
| IMpRecvHandle | 020c0ab0 | `ConstructMpRecvHandle` | 0x38 | `MpRecvHandle` |
| CMpSimpleSendHandle | 020c0acc | | | `MpSimpleSendHandle` |
| CMpSimpleRecvHandle | 020c0a94 | | | `MpSimpleRecvHandle` |
| CMpSRMgr::CSysSendHandle | 020c0aec | `ConstructMpSysSendHandle` | 0x50 | `MpSysSendHandle` |
| CMpSRMgr::CSysRecvHandle | 020c0a40 | `ConstructMpSysRecvHandle` | 0x5C | `MpSysRecvHandle` |

`gMpMgr` (0x021a2b34) holds the CMpMgr: `GetOrCreateChannelManager`
allocates it on first use, `ReleaseGlobalTransferObject` deletes it.
`InitDefaultChannelConfig` writes the defaults (GGID 0x3FFF23, 15, 4, 900,
0, 4, 4, 1, 3). `DestructMpSRMgr` is CMpSRMgr's destructor.

Handle vtable slots: 0, 1 destructors, 2 onReset (`ResetMpHandle` calls
it), 3 update (senders: `UpdateChannelRetryTimer`), 4 senders
hasDataToSend / receivers receive a packet (`ReceiveSimplePacket`,
`ReceiveRecordPacket`), 5 senders build a packet (`BuildSimpleSendPacket`,
`BuildRecordPacket`). C++ virtual calls match where calls through a C
function-pointer table do not (`MP_VIRTUALS`).

### Handles

| Offset | Field | Notes |
| --- | --- | --- |
| 0x04 | state | 0 idle, 1 registered, 2 active, 3 done, 4 failed (`enum MpHandleState`) |
| 0x08 | size | bytes to move |
| 0x0C | progress | bytes done (`SetMpHandleProgress`) |
| 0x10 | packetSize | record handles: a 2-byte header and packetSize - 2 bytes |
| 0x14 / 0x18 | packetIndex / window | `GetMpHandlePacketNumber` = window * windowSize + packetIndex |
| 0x1C | windowSize | 256 |
| 0x20 | `finished` | senders: stops the retry timer |
| 0x21 | `succeeded` | done or failed |
| 0x24 | doneMask | AIDs that need nothing more |

`SetMpHandleRegistered(h, 1)` moves 0 to 1; with 0 it moves 1 to 0 and 2
to 3 or 4. `StartMpHandle` moves 1 to 2. Destructors and `ResetMpHandle`
assert the handle is not busy.

Senders add: 0x28 port, 0x2C aid, 0x30 unknown (1), 0x34 destMask (0xFFFF;
255 for the system senders), 0x3C windowAckMask, 0x40 retryTimer (30
frames, then rewind by one packet). Simple senders: 0x44 data, 0x48
dataSize. System senders: 0x44 manager, 0x48 record, 0x4C sequence (below
256, the low byte of the packet header).

Receivers add: 0x28 port, 0x2C aid, 0x30 tag, 0x34 claimed, 0x35 skipped
(a later packet than expected arrived). Simple receivers: 0x38 buffer,
0x3C size. System receivers: 0x38 manager, 0x3C data[24], 0x54 sequence,
0x58 lastSequence (-1).

Ports 0-12 are the caller's; 13 is the record channel for record kinds
1-7, 14 for kinds 8-10 (`ServiceSendQueue` picks by the sender's port).

### CMpSRMgr

| Offset | Field |
| --- | --- |
| 0x04 | myAid (16 none, 0 parent) |
| 0x08 | peerDataSize |
| 0x0C-0x24 | received-packet ring (data, aids, sizes, slots, slot size, head, tail) |
| 0x28 | remotePorts[32] (`MpRemotePort`: tag, aid, port, ready, removed, owner) |
| 0x1A8 | count |
| 0x1AC | records[64] |
| 0x7AC / 0x8AC | queue[64] / queueCount |
| 0x8B0 | sequence (1-255, `NextSequenceNumber`) |
| 0x8F4 / 0x944 | the system senders (port 13 / 14) |
| 0x994 / 0xF54 | the system receivers [16] per AID (port 13 / 14) |
| 0x1514 / 0x151A | kind-1 count / kind-2 seen |
| 0x1516 / 0x1518 | peerStateSent / peerBits |
| 0x151C | queueOverflow |
| 0x1520 | peers[16] (`MpPeer`: connected, value, data, updated, changed) |
| 0x15E0 | senders[16] |
| 0x1620-0x1628 | work buffer (pointer, size, stride) |
| 0x162C / 0x1630 | next send id / sends in flight |
| 0x1634 | sendRequests[10] (`MpSendRequest`) |
| 0x16D4 | receivers[16] |
| 0x1714 | nextTag (never 0) |

`HandleMpRecord` dispatches received records. `ProcessSendResults`
(0x0201c4c0) copies the done flags of the WM send requests with
interrupts off, hands each result to `IsSendSlotComplete` (rewind on
failure), clears the requests, runs every sender's update and retires
finished senders or senders with no AID left.

### Records

`MpRecord` is 24 bytes: kind at 0, payload 0x04-0x0F, aid at 0x10
(destination or source peer), delay at 0x12 (sent at 0;
`DecrementChannelTimers` counts down) and interval at 0x14 (resent: after
sending, a copy is queued again). On the air a record takes 1 + 0 to 9
bytes (`GetEncodedRecordSize`).

| Kind | Payload | Built by | Meaning |
| ---: | --- | --- | --- |
| 1 | byte | `ClearChannelRecordsForBoth` | sent with 0 and 1 to a newly connected child; counted against 0x1514, *probably* a handshake |
| 2 | none | `EnqueueChannelRecordsForMask` | *probably* the parent's "session over": a child ends with error 4 |
| 3 | aid, state, value | `QueuePeerStateRecords` | peer state; parent to all, child to parent |
| 4 OPEN | tag, port | `QueueOpenChannelRecord` | a receiver was opened |
| 5 CLOSE | tag | `QueueCloseChannelRecord` | a receiver was closed (drops a still-queued OPEN instead) |
| 6 CLAIM | tag | `EnqueueClaimRecord` | a sender took an open receiver |
| 7 REJECT | tag | `QueueRejectRecord` | an open receiver was dropped |
| 8 | tag, port, packet | `QueueChannelEventRecord` | resend from `packet` |
| 9 | tag, window, port | `EnqueueChannelPacketRecord` | the window is complete; resent every 30 frames |
| 10 | tag, window, port | `QueueChannelCommandRecord` | the sender's answer to 9 |

`MessagesEqual` compares kind, aid and the kind's fields;
`ContainsMessage` keeps kind 8 from being queued twice.

### Ports and the window protocol

A receiver registered with `RegisterPendingChannelItem` gets a tag, and an
OPEN record goes to its peer, whose manager lists the remote port
(`AddChannelEntry`). A sender on the same port claims one open port per
AID it still has to serve (`ComputeChannelMask`: destMask & ~doneMask; a
parent excludes itself, a child serves only AID 0) with
`ClaimChannelEntries`, sending CLAIM records;
`AreOwnedChannelEntriesReady` tells when all claims went out. CLAIM at the
receiver sets `claimed`; REJECT ORs the AID into its doneMask, and the
next `UpdateMpReceivers` closes it.

Then the data:

- A receiver that sees a later packet than expected sets `skipped`;
  `UpdateMpReceivers` turns it into a kind-8 record and the sender rewinds
  (`HandleResendRecord`, `RewindMpSendHandle`).
- A receiver with a full window sends kind 9, every 30 frames. The sender
  (`HandleWindowDoneRecord`, `AckMpSendWindow`) moves to the next window,
  or with nothing left ORs the AID into `windowAckMask` and sets
  `finished` once every AID it serves confirmed. It answers with kind 10.
- Kind 10 at the receiver: `CancelWindowRecords` drops its queued kind-9
  records and `HandleWindowReplyRecord` / `AdvanceMpRecvWindow` move to
  the next window, or set `finished` when no bytes are pending.
- Records of kinds 8-10 are not window-confirmed themselves: a record
  sender's window carrying one counts as acknowledged by every AID once
  its last packet went out.

On the record ports the tag of a kind 8 or 9 record is the record
sender's sequence. `HandleWindowReplyRecord` uses the port-13 receivers
for port 14 too (why is open).

### WM send requests

`WirelessUpdate` (0x0201a108, not matched) is the per-frame driver. It
fills a free `MpSendRequest` (sender, packet, id, done, failed) with the
next id, counts it in flight and passes the id to
`WM_SetMPDataToPortEx`. The WM callback (`HandlePortSendResult`) calls
`CompleteMpSendRequest`: one fewer in flight, done, failed. The next
`ProcessSendResults` hands the results to the senders.

### CMpMgr, the session

CMpMgr drives the NitroSDK wireless manager (WM) through a state machine.
The important fields (all in `MpMgr`):

| Offset | Field | Notes |
| --- | --- | --- |
| 0x0C | wmBuffer | WM_Init's 0xF00-byte system buffer (`AllocMpWmBuffers`); nothing runs while 0 |
| 0x10-0x1C | MP receive and send buffers and sizes | |
| 0x20 | ggid | 0x3FFF23 (the SDK samples' range) |
| 0x24 | field24 | 15; *probably* WM's maxEntry |
| 0x25 | foundParentSlots | 4 |
| 0x26 | parentLifetime | 900; a found parent is dropped after it + 60 frames |
| 0x2C / 0x30 | parentDataSize / childDataSize | 4; *probably* parentMaxSize / childMaxSize |
| 0x34 | maxPlayers | 1 |
| 0x35 | dmaChannel | 3 |
| 0x38 | sr | the CMpSRMgr |
| 0x1750 | srMgr | the CMpSRMgr in use (`SetMpSRMgr`) |
| 0x1754 | sessionValue | a key: first word of the parent's beacon game info; children compare it |
| 0x1758 | gameInfo[0x70] | the parent's beacon game info |
| 0x17C9 | field17C9 | 0xFF after construction; the AID the parent gave (`HandleConnectEvent`) |
| 0x17CA | connections[16] | 0x23 bytes each (`SetMpConnection`) |
| 0x1A5C | parentParam | WMParentParam (channel at +0x32, TGID at +0x0C) |
| 0x1A61 | acceptingChildren | WM_ATTR_FLAG_ENTRY |
| 0x1A64 / 0x1AD4 | wmGameInfo / stagedGameInfo | |
| 0x1B44-0x1B47 | gameInfoChanged, SetBusy, SetDone, SetRetry | `UpdateChannelGameInfo`, `HandleSetGameInfoResult` |
| 0x1B48-0x1B4C | bestBusyRatio, bestChannels, nextChannel | channel measurement |
| 0x1C30 / 0x1C74 | scanBuffer / scanParam | |
| 0x1C90-0x1C92 | reconnecting, reconnectRequested, reconnect count | |
| 0x1C94 / 0x1FA4 | foundParents[4] / scanResults[4] | WMBssDesc + a u16 timer |
| 0x22B4 | chosenParent | `ConnectToChosenParent` |
| 0x2378 | state | `enum MpState` |
| 0x237C | stateQueue[16] | end marker 11 |
| 0x23BC-0x23BE | stepBusy, stepDone, stepFailed | |
| 0x23C0 / 0x23C1 | shuttingDown / scanning | |
| 0x23C3 / 0x23C4 | parentMode / childMode | `StartMpParentSession` / `StartMpChildSearch` |
| 0x23C8 / 0x23CC / 0x23D0 | pendingError / error / errorRaised | |
| 0x23D1-0x23D3 | resetting, resetDone, resetFailed | |

`GetMpParentPacketSize` and `GetMpChildPacketSize` add the packet headers
to the data sizes; `SelectMpPacketDataSize` raises both to the largest
even size that still fits.

### States

| State | Name | Entered by (WM call of the step) |
| ---: | --- | --- |
| 0 | NONE | 1->0 `WM_Finish` |
| 1 | INITIALIZED | 0->1 `MpStepInitWm`: WM_Init, port callback on port 12 |
| 2 | ENABLED | 1->2 *probably* WM_Enable |
| 3 | IDLE | 2->3 *probably* WM_PowerOn |
| 4 | SCANNING | 3->4, 4->4 `MpStepStartScan` (WM_StartScan) |
| 5 | CHILD_CONNECTED | 3->5 WM_StartConnectEx |
| 6 | CHILD_MP | 5->6 WM_StartMP |
| 7 | CHANNEL_CHOSEN | 3->7 channel measurement (`MeasureNextChannel`, WM_MeasureChannel) |
| 8 | PARENT_READY | 7->8 WM_SetParentParameter |
| 9 | PARENT | 8->9 *probably* WM_StartParent |
| 10 | PARENT_MP | 9->10 WM_StartMP |

The way back: 2->1 *probably* WM_Disable, 3->2 *probably* WM_PowerOff,
4->3 *probably* WM_EndScan, 5->3 WM_Disconnect, 6->5 and 10->9 WM_EndMP,
9->8 *probably* WM_EndParent, 8->7 and 7->3 nothing. The step table
(0x020b76cc, `LookupMpStepHandler`) has 21 {from, to, handler} entries;
handlers return 0 done, 1 WM call in progress, 2 failed. Longer moves come
from the route table 0x020b781c (`QueueMpStates`): 0->3 by 1, 2; 3->6 by
5; 3->10 by 7, 8, 9, and back. So 6 is a child exchanging data and 10 a
parent exchanging data.

`UpdateMpSession` (0x0201e4dc) runs the queue each frame: `FinishMpStep`
acts when a step's callback ran (`CompleteMpStep`, `FailMpStep`).

### Errors

| Error | Meaning |
| ---: | --- |
| 1 fatal | WM_Init or the port callback failed, no channel allowed, the state queue overflowed |
| 3 | the chosen parent left the scan list |
| 4 | a kind-2 record arrived (child) |
| 5 | a WM call failed, the receive ring is full, or the record queue overflowed |

`RaiseMpError` keeps the first error unless the new one is fatal.
`UpdateMpSession` reports it in the frame it is raised
(`PollChannelReadyState`) and moves it to `error` the frame after; while
`error` is set `QueueMpStates` refuses and the session stops early. After
an error the session resets (`resetting`). `ClearMpError` clears a
non-fatal error in IDLE.

### WM callbacks

Each WM callback goes through a 0x1C-byte `Wireless_*` stub that loads
`gMpMgr` and calls the handler with the callback record (layouts in
transfer_worker.h, `TransferWm*`):

| Handler | WM call |
| --- | --- |
| `HandleScanResult` (0x02020120) | WM_StartScan: keeps parents whose first game-info word is `sessionValue` |
| `HandleConnectEvent` | WM_StartConnectEx: the AID, the parent's MAC, up to 4 connect tries |
| `HandleChildStartMPEvent` (0x020204f4) | WM_StartMP as a child |
| `HandleStartParentEvent` (0x020206b8) | WM_StartParent |
| `HandleParentStartMPEvent` (0x02020800) | WM_StartMP as a parent |
| `HandleMeasureChannelResult` (0x0201fc80) | WM_MeasureChannel: keeps the least busy channels |
| `HandlePortSendResult` (0x0201fe10) | port send |
| `HandlePortRecvEvent` (0x0201febc) | port 12 receive: copies the packet into the ring |
| `HandleSetGameInfoResult` (0x0201ff60) | WM_SetGameInfo |

`UpdateChannelGameInfo` (0x020208ec) sends the staged game info with
`WM_SetGameInfo` (GGID, TGID, the entry flag). Event numbers passed to
`CompleteMpStep` / `FailMpStep`: 4 scan, 5 connect, 6 child MP, 9 parent
start (11 on its error), 10 parent MP.

## The Wi-Fi Connection worker

0x02020b98-0x02026560 is the game's Nintendo Wi-Fi Connection worker
(`TransferWorker`, transfer_worker.h). It wraps NitroDWC, which is in
ov030. The ov030 routines are mostly unnamed; the DWC names below come
from argument sizes, return values and error code ranges and are
probable. Check failures call `TransferAssertFailed` (0x02020b8c) with a
source line.

### The object and its thread

`TransferWorker` is a 0x31FC-byte singleton: `CreateTransferWorker`
allocates it and `ConstructTransferWorker` builds it;
`GetOrCreateTransferWorker` keeps it in a 4-byte holder
(`gTransferWorkerHolder`, 0x021a2b38). ov005 calls
`GetOrCreateTransferWorker`.

Unless `manualUpdates` is set the work runs on its own thread
(`RunBackgroundWorker`; stack 0x2000 bytes). The thread runs one
`UpdateTransferWorker`, clears `updatePending`, sets `threadIdle` and
sleeps. `RunSceneLoop` calls `RequestWorkerUpdate` once a frame: it runs
`ExchangeTransferRequests` itself when no update is pending (the thread is
asleep), sets `updatePending` and wakes the thread.
`ExchangeTransferRequests` carries out the request flags (0x3113-0x31A2)
and writes the status block (0x31A4-0x31F8), which the `Transfer_Get*`
accessors (0x02026428-0x02026534) read. So the game thread never touches
the worker's own fields.

| Offset | Field | Notes |
| --- | --- | --- |
| 0x0 / 0x1 | initialized / manualUpdates | |
| 0x4 | linkLevel | 0-3 (DWC_GetLinkLevel) |
| 0x8 | config | `TransferConfig`, 0x70 bytes (`InitTransferConfig`) |
| 0x78-0xA4 | user data and friends | DWCUserData, 12-byte friend records, flags, key |
| 0xA8 / 0x10C | inetControl / friendsMatchControl | |
| 0xF1C | level | `enum TransferLevel` |
| 0xF20 | levelQueue[16] | end marker 3 |
| 0xF63 | levelBusy | |
| 0xF66-0xF6B | inetStarted, inetConnected, friendsMatchRunning, loggedIn, serversUpdated, ndStarted | |
| 0xF78 | levelStep | member-function pointer |
| 0xF80 | linkState | 0-10 (`AnswerTransferEvent`) |
| 0xF84-0xF98 | errorState, localError, ... errorCode, errorType | |
| 0xF9C / 0xFAC | eventKind[4] / eventValue[4] | events for the game |
| 0xFBC / 0xFC1 / 0xFEA | operationA / B / C | 5-byte `TransferOperation` |
| 0xFC6-0xFE9 | the download library state | |
| 0xFF0-0x103C | operation C state | |
| 0x1040 | slots[2] | login and update-servers results |
| 0x1050 | thread | |
| 0x3110-0x3112 | updatePending, threadIdle, stopThread | |

`TransferConfig` defaults: priority 16, mode 1, DMA 3, SSL priority 20,
and a name. Its +0x18 is the game code, +0x1C/+0x20/+0x24 the product ID,
game name and secret key given to DWC_InitFriendsMatch, +0x60/+0x64 the
download library's game code and password, +0x68 operation C's init data.
Strings next to CGameApp's RTTI ("UORE", "6vwCT1", "madeinoreds",
"YakSiVQxhEqpPCH3") are *probably* these defaults (not checked).

### Levels

| Level | Name | Meaning |
| ---: | --- | --- |
| 0 | OFFLINE | |
| 1 | INTERNET | *probably* connected to an access point |
| 2 | LOGGED_IN | *probably* logged in to the friends-match server; ov030 0x0221735c (`ProcessFriendsMatch`) runs every update |

The worker moves one level at a time (`gTransferLevelMoves`,
`LookupLevelMoveStart`); 0 to 2 goes through 1 (`gTransferLevelPaths`).
`RunQueuedStateTransitions` runs the start routine of the move to
`levelQueue[0]`: it returns 0 done (the level is committed), 1 wait (it
installed a `levelStep` that runs every update and ends the move with
`EndLevelStep`), or 2 failed (the queue is cleared).

| Move | Start | Step |
| --- | --- | --- |
| 0->1 | 0x02023db0 | `ConnectInternetStep`: DWC_InitInetEx, DWC_ConnectInetAsync |
| 1->0 | 0x02023f70 | `DisconnectInternetStep` |
| 1->2 | `StartLoginStep` | `LoginStep`: the login |
| 2->1 | 0x02024468 | none: *probably* DWC_ShutdownFriendsMatch, clears `friendsMatchRunning` |

With nothing queued the level's idle action runs
(`gTransferLevelIdleActions`: `InternetLevelIdle`, `LoggedInLevelIdle`);
both queue the move down one level on a disconnecting error (2 or 4) once
`IsConnectionReady` allows it. `config.mode` 0 aims for level 1, mode 1
for level 2 (`IsAtTargetLevel`, `AdvanceNetworkStateMachine`).

At start `InitTransferWorker` loops on DWC_Init (0x700-byte work)
until it returns 0, pushing an event on result 3 (DESTROY_OTHER_SETTING).
`RunWfcSetupUtility` (0x020211f4) runs DWC_StartUtility (0x40000-byte
work) with the language from `gWfcUtilityLanguages` and the parameter
from `gWfcUtilityParams` (TOP_MENU or SETTING for USA, EUR, JPN, common):
the Wi-Fi setup utility.

### Login

`LoginStep` (0x020240dc) runs DWC_InitFriendsMatch (with the config's
product ID, game name and secret key), DWC_LoginAsync and
DWC_UpdateServersAsync. Their results land in `slots[0]` and `slots[1]`
(started, answered, DWCError) through `OnLoginDone` and
`OnServersUpdated`. `loggedIn` and `serversUpdated` record success. At
the end the worker refreshes its own friend data (`refreshOwnFriend`,
`RefreshOwnFriendData`). The friend-list callbacks (`OnFriendStatusChanged`,
`OnFriendDeleted`, `OnBuddyFriend`) and the friend helpers
(`IsFriendKeyValid`, `MakeFriendFromKey`, `IsSameFriend`, `AddFriend`,
`SetFriendAt`, `CompactFriendList`) work on the 12-byte friend records
(*probably* DWCFriendData). `IsFriendKeyValid` reads the status copy of
the user data, so the friend-key checks run on the game thread.

### Operations and the download library

Three 5-byte operation records (bytes enabled, started, running,
finishing, idle; `BeginTransferOperation`, `EndTransferOperation`):

- **A**: the connection itself; a disconnecting error clears its
  `enabled`.
- **B**: the Nintendo download library (DWC_Nd*), `UpdateNdOperation`
  (0x02025334). It runs DWC_NdInitAsync with the config's game code and
  password, then file list (`StartNdFileListRequest`) and file
  (`StartNdFileRequest`) requests, and DWC_NdCleanupAsync when stopped.
  `ndFailed` (0xFC7) is set by a refused request or a failed call; the
  game clears it.
- **C**: *probably* the ranking library (DWC_Rnk*),
  `UpdateRankingOperation` (0x02025da4): an init with the config's data
  and the user data, a process and a state call, a shutdown; three call
  kinds, the second two with a follow-up request; a 7200-update timeout in
  state 2. The state numbers the code acts on (2 busy, 3 failed) do not
  fit DWCRnkState in tools/NitroDWC (2 PUT_ASYNC, 3 GET_ASYNC), so
  "ranking" stays a guess.

The game's numbered commands (`reqCommand` 1-12, the StartNetwork*
routines) run only while C is running; requests for B only while B is
running.

### Errors and events

`CheckForTransferError` maps the DWC error type to `errorState`:

| errorState | From |
| ---: | --- |
| 0 | none, or a LIGHT error (cleared) |
| 1 | SHOW_ERROR, SHUTDOWN_GHTTP, SHUTDOWN_ND |
| 2 | SHUTDOWN_FM, DISCONNECT (also sets errorNeedsShutdown, disables operation A) |
| 3 | FATAL |
| 4 | localError 4 (as DISCONNECT) |
| 5 | localError 5 (as FATAL), e.g. a full level queue |

3 and 5 are never cleared and stop `UpdateTransferWorker`.
`ClassifyConnectionError` groups the DWC error code (20000-80430) into
1-14, *probably* the message to show. `GetReportedErrorState` and
`GetReportedErrorCode` give the reported state and the negated code.

Events for the game sit in a 4-slot queue (`eventKind`, `eventValue`;
`PushTransferEvent`, `PopTransferEvent`). `AnswerTransferEvent`
(0x02021ae8, game side) steps `linkState` 0-10 with the game's answer 0-3
and pops the event. `GetHeadEventGroup` maps the head event to a group 0-2
(kind 1 codes through `gTransferEventGroups`, kind 2 to 2, kind 3 to 0).
The meanings are open; *probably* prompts shown in ov005.

## Matching notes

Shapes that recur in these files; each is commented where it occurs.

- **Virtual calls.** A call through a C table of function pointers
  (`obj->methods->name(obj)`) compiles differently from a C++ virtual call
  (MWCC loads `r0` before the vtable). Sources matched from virtual calls
  use C++ views: `DISPLAY_VIRTUAL(obj)->Name()` (display.h),
  `MP_VIRTUALS(h)` (multiplayer.h), local `struct` declarations with
  virtual slots (the scene manager, the app). Callback slots are called
  through file-local member-pointer types, which compile the same as the
  `SceneCallback` unions.
- **Second link names.** Some functions need a callee or a table under a
  second link name: `FillTilemapCells` calls the DMA fill under two names,
  `SetMotionBob` calls through `target_0200d7bc_a8`, `LookupMpStepHandler`
  and `QueueMpStates` read their tables through symbols 8 and 4 bytes in,
  `TransferWorker`'s level tables are read at byte offsets. One name gives
  different relocations.
- **Byte-address arithmetic.** Several Mp functions (`SetMpPeer`,
  `ClearMpConnections`, the remote port and receiver lists) and
  `SetupHelpTextLayer` keep byte-address arithmetic for array elements;
  indexed forms compile differently. `UpdateChildStates` needs a signed
  literal stride (sizeof is unsigned).
- **std::min/max through pointers.** MSL helpers selected by pointer stay
  as pointer selections (`GetPointerVectorCapacity`, the Mp buffer sizes,
  `SetMpHandleProgress`).
- **volatile.** A few reads or locals must be `volatile` (iterator copies
  in the vector code, the copy length in `BuildRecordPacket`, the
  interrupt state in `StartMpParentSession`, `levelQueue[0]` in
  `RunQueuedStateTransitions`, the main brightness write of the soft
  reset).
- **Argument widths.** Unprototyped or `...` declarations keep the
  retail argument widths: the motion builders `SetSlideOutMotion` and
  `SetDiagonalSlideOutMotion` take int prototypes, request bytes of
  `ExchangeTransferRequests` must be unsigned char, and `WriteCardData`
  calls its helper with arguments it does not take.
- **Signed shifts.** Signed divisions by powers of two stay
  shift-and-round expressions (`EvaluateCubicCurve`, `UpdateSpritePulse`).
  Canvas code that divides `(x + clip) % height` needs `(unsigned)clip`.
- **Bit fields.** The display flags are read with bit-field loads, so
  tests written with masks compile differently. Functions that m2c gave a
  return value (the stored flag byte left in `r0`) compile the same as
  void functions.
- **Old headers removed.** `src/guided_codegen/usa/channel_entries.h` and
  `pending_records.h` are gone; all Mp sources use multiplayer.h.
  `widget_children.h` is still used by 0x0200fef8 and ov005 0x0220374c.
- **Scripted writes.** Write files with LF endings (Python on Windows:
  `open(..., newline='')`) and check `#define` line continuations after a
  scripted write.

## Corrections for other headers and docs

From the notes; not applied to those files yet.

- record_home.h `RecordHomeManager.mode` (0x74) is `previousMode`, the
  mode of the scene that left or was suspended last; the function it
  calls `SetSpriteAnimation` is `ReplaceSceneMode`.
- scene.h: `ScreenSettings.busy` is the master brightness; `unknown14`,
  `unknown48`, `unknown60`, `unknown64`, `unknown6C` as in
  [Display settings](#display-settings); `BgLayer.visible` means "upload
  every frame"; `SceneHelpText.changed` reads as "no new text waiting".
- menu_ui.h: `MenuSprite.motionFlags` bit 0 is reverse (not "runs"), bit
  2 pauses; 0x020c054c is the name string "7CSprite"; `MenuLayout.unknown6`
  is the touch width and height and 0x18-0x40 hold five callbacks;
  `MenuList.unknownD4` is `sortChildren`.
- display.h: `motionAnimation` (0x34) is the current keyframe index and
  `motionNextAnimation` (0x36) its animation; slot 12 is TOUCHED for a
  touch history entry; flags bits 0-2 are one touch-shape field.
- graphics_editor.h `GraphicsTileLayer` and microgame_maker.h
  `MakerTileLayer` are `CanvasTileLayer`; the names "ResizeBuffer",
  "FreeBuffer" and "BurstParticle" in graphics_editor.md are guesses.
- Library names that fit (not renamed): `BuildWindowControl` (0x020913d4)
  *probably* G2x_SetBlendAlpha_, `SetDisplayBlendParams` (0x02091418)
  G2x_SetBlendBrightnessExt_, `EncodeSignedBrightness` (0x0208fe4c)
  GXx_SetMasterBrightness_; several NitroSystem OAM and cell animation
  functions in 0x02088000-0x02089b20.

## Open questions

- `Task` fields 0x04-0x10; how the update lists are ordered (positive vs
  non-positive priority).
- Who sets the scene manager's `unwind` and `destination`; factory slot 3
  (`LoadSceneOverlaysAndInit`) was not read.
- Mode 0's class: *probably* CBoot; mode 8's role.
- `CGameApp.unknown14` and the users of `countFrames`; the byte at
  `gKeyInput + 0x78` set on a soft reset.
- Who sets the lid flags `canSuspend`, `powerOffOnClose` and
  `blankOnClose`.
- `SoundSystem` 0xD4008-0xD5028 and 0xD50D0/D1/DC/E4; stream effects 0
  and 5 (not matched).
- `SpriteImage.screenGap` and the 0x9E bits; the 5th argument of
  `UploadSpriteTilesToVram`; who uses `TextTagState`.
- Display object slot 3's users; flags21 bits 1 and 3 (who sets them);
  CActiveMessage's constructor and size; CDisplayObjectFade's size;
  `DeleteWidgetAt` frees a character without running its destructor
  (to verify).
- Who plays the reverse-built motions forward; `loopStart`'s units (added
  to 20.12 time but compared with frame numbers); curve 9.
- What `LoadTwoResources("Data")` does.
- `CanvasBitmap` 0x74; the spin (0x0201567c) and burst (0x020164bc)
  effects are not matched, their looks are guesses.
- What PM command 0x11 sets (CMic 0x0C), the sampling rate, and what uses
  the detected note.
- Local wireless: the meaning of record kinds 1, 2 and 10's details and of
  the peer state and value; whether `field24` is WM's maxEntry and
  `maxPlayers` is named right; `MpConnection.field0` and the layout of a
  connection (see below); `field17C8`, `field1A60`, `field23C2`,
  `field23C5`, `field23C6`, 0x04/0x08, 0x1C78-0x1C8F; MpSRMgr 0x8B4-0x8F3
  and `MpSendHandle` 0x30.
- The connection entries: the notes of the two halves disagree. One reads
  each 0x23-byte entry as field0, aid, ssid[24], macAddress[6] and flags
  (as multiplayer.h has it); the other has `HandleConnectEvent` copy the
  parent's MAC to 0x17CC, which is the start of `connections[0].ssid` in
  that layout.
- Wi-Fi worker: what operations B and C and the twelve `reqCommand`
  routines do; `linkState` 0-10 and the event codes; `TransferConfig`
  unknown fields and the default strings; `statusFlag4` and `status31C8`.
