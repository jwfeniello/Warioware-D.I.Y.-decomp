/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFrameResizeScreen ov017_021fa688_usa_OpenFrameResizeScreen
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define GetObjectAnimationByte target_02030fec
#define SetEntryAnimation target_02011960
#define ResetAnimationIfActive target_0200e460
#define gMessageBank target_021a2760
#define ShowFrameResizePromptMsg0D target_021fdac4
#define ShowFrameResizePromptMsg11 target_021fdb10
#define LoadFrameResizeScreen target_021fe324
#define RenderResizedFramePreview_021fde64 target_021fde64
#define ShowObjectAnimationFrames target_021ff4e0
#define SetModeIfChanged target_020176c4
#define GetMessageString target_0200c3cc
#define GetFreeObjectTileCount target_0203135c
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte16 target_02031458
#define SquarePlusOne16 target_02031868
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define CreateObjectAnimation target_0202ed94
#define ActivateButtonAndPlaySound target_02037bd4
#define SetFrameCopySprite_021ff414 target_021ff414
#define RestartControlAnimation target_0200f274
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define SetAnimationCallback target_0200ee5c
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
extern u8 gMessageBank[];
extern int target_021a2ba4;
signed char GetObjectAnimationByte(u8 *, int);
void ShowFrameResizePromptMsg0D(u8 *), ShowFrameResizePromptMsg11(u8 *), LoadFrameResizeScreen(u8 *, int),
    RenderResizedFramePreview_021fde64(u8 *, int), ShowObjectAnimationFrames(u8 *, int),
    SetEntryAnimation(u8 *, int, int), ResetAnimationIfActive(u8 *),
    SetControlVisibility(u8 *, int), SetModeIfChanged(u8 *, u8 *);
u8 *GetMessageString(u8 *, int);
}

extern "C" void OpenFrameResizeScreen(u8 *scene) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  scene[88] &= ~128;
  signed char dest = GetObjectAnimationByte(*owner, target_021a2c64);
  signed char source = GetObjectAnimationByte(*owner, target_021a2ba4);
  int large = dest >= source ? dest : source;
  int small = dest <= source ? dest : source;
  if (dest < source)
    ShowFrameResizePromptMsg0D(scene);
  else
    ShowFrameResizePromptMsg11(scene);
  LoadFrameResizeScreen(scene, large);
  *(int *)(scene + 0xfbd4) = target_021a2ba4;
  RenderResizedFramePreview_021fde64(scene, dest);
  ShowObjectAnimationFrames(scene, dest);
  SetEntryAnimation(scene + 0x8c70, 0, *(int *)(scene + 0xfbd0));
  *(short *)(scene + 0x8df4) = 128;
  *(short *)(scene + 0x8df6) = 96;
  SetEntryAnimation(scene + 0x8de0, 0, small);
  unsigned short extent = (small + 1) * 8 + 2;
  *(unsigned short *)(scene + 0x8dfa) = extent;
  *(unsigned short *)(scene + 0x8dfc) = extent;
  {
    MemberCallbackRecord cb = target_02205524[58];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x8e3c) = cb;
  }
  SetAnimationActive(scene + 0x3160, 1);
  SetAnimationActive(scene + 0x3440, 1);
  ResetAnimationIfActive(scene + 0x3160);
  ResetAnimationIfActive(scene + 0x3440);
  SetControlVisibility(scene + 0x2678, 1);
  SetControlVisibility(scene + 0x35b0, 0);
  SetControlVisibility(scene + 0x8a28, 1);
  {
    MemberCallbackRecord cb = target_02205524[57];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 12748) = cb;
  }
  {
    MemberCallbackRecord cb = target_02205524[56];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 13484) = cb;
  }
  SetModeIfChanged(
      scene + 0x22e4,
      GetMessageString(gMessageBank, dest < source ? 0x110003 : 0x110004));
}
