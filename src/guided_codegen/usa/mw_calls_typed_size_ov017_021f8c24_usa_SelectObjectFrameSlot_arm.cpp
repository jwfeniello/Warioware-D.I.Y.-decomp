/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectObjectFrameSlot ov017_021f8c24_usa_SelectObjectFrameSlot
#define MoveSpriteToObjectPos target_0200f144
#define PlaySoundEffect target_02005ba4
#define SetAnimationCallback target_0200ee5c
#define GetObjectAnimationByte target_02030fec
#define RefreshObjectAnimationSelector_021fe400 target_021fe400
#define RenderResizedAnimationFrames target_021fdd2c
#define ShowObjectAnimationFrames target_021ff4e0
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte16 target_02031458
#define SetAnimationActive target_0200ee2c
#define RefreshObjectAnimationControls target_021fe5a8
#define GetFreeObjectTileCount target_0203135c
#define SquarePlusOne16 target_02031868
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define CreateObjectAnimation target_0202ed94
#define ActivateButtonAndPlaySound target_02037bd4
#define SetFrameCopySprite_021ff414 target_021ff414
#define RestartControlAnimation target_0200f274
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c64, target_021a2ba0;
extern MemberCallbackRecord target_02205524[], target_020bfc00;
unsigned short GetFreeObjectTileCount(u8 *), GetObjectFrameTileCount(u8 *, int);
int GetObjectAnimationByte16(u8 *, int, int), SquarePlusOne16(int);
void PlaySoundEffect(u8 *, int), ShowSelectionPromptMessage(u8 *, int, u8 *, int),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    CreateObjectAnimation(u8 *, int, int), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    SetFrameCopySprite_021ff414(u8 *, int), RestartControlAnimation(u8 *, int),
    SetObjectCapacitySprite_021ff348(u8 *, int), SetAnimationActive(u8 *, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int);
}
extern "C" {
int GetObjectAnimationByte(u8 *, int);
void RefreshObjectAnimationSelector_021fe400(u8 *), RefreshObjectAnimationControls(u8 *),
    RenderResizedAnimationFrames(u8 *, int, int, int), ShowObjectAnimationFrames(u8 *, int),
    MoveSpriteToObjectPos(u8 *, u8 *, int, int);
}

extern "C" void SelectObjectFrameSlot(u8 *scene,
                                                         u8 *button) {
  int frame = button[188] - 20;
  if (*(int *)(scene + 0xfbc4) == -1) {
    u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
    *(int *)(scene + 0xfbcc) = GetObjectFrameTileCount(*owner, target_021a2c64);
    if (*(int *)(scene + 0xfbd0) == frame) {
      RefreshObjectAnimationSelector_021fe400(scene);
      RefreshObjectAnimationControls(scene);
      return;
    }
    *(int *)(scene + 0xfbd0) = frame;
    int size = GetObjectAnimationByte(*owner, target_021a2c64);
    *(int *)(scene + 0xfbd4) = target_021a2c64;
    RenderResizedAnimationFrames(scene, size, 0, 0);
    ShowObjectAnimationFrames(scene, size);
    RefreshObjectAnimationSelector_021fe400(scene);
    MoveSpriteToObjectPos(scene + 0x6488, button, 8, 4);
    MoveSpriteToObjectPos(scene + 0x65f8, button, 8, 4);
    {
      MemberCallbackRecord cb = target_02205524[88];
      cb.encodedThisAdjustment -= 112;
      SetAnimationCallback(scene + 0x9ec8, 0, cb);
    }
    {
      MemberCallbackRecord cb = target_02205524[87];
      cb.encodedThisAdjustment -= 112;
      SetAnimationCallback(scene + 0xa280, 0, cb);
    }
    PlaySoundEffect(scene + 0x2668, 14);
  } else {
    u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
    if (!GetObjectAnimationByte16(*owner, target_021a2c64, frame) &&
        *(int *)(scene + 0xfbd0) != frame &&
        *(int *)(scene + 0xfbc4) != frame) {
      *(int *)(scene + 0xfbd0) = frame;
      SetAnimationActive(scene + 0x9ec8, 0);
      MoveSpriteToObjectPos(scene + 0x65f8, button, 8, 4);
      int size = GetObjectAnimationByte(*owner, target_021a2c64);
      *(int *)(scene + 0xfbd4) = target_021a2c64;
      RenderResizedAnimationFrames(scene, size, 0, 0);
      ShowObjectAnimationFrames(scene, size);
      PlaySoundEffect(scene + 0x2668, 14);
    }
  }
}
