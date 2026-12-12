/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFrameCopyGrid ov017_021fa038_usa_OpenFrameCopyGrid
#define gMessageBank target_021a2760
#define GetObjectAnimationByte target_02030fec
#define GetFreeObjectTileCount target_0203135c
#define GetMessageString target_0200c3cc
#define PopulateObjectAnimationSelector target_021fd148
#define RenderResizedAnimationFrames target_021fdd2c
#define ShowObjectAnimationFrames target_021ff4e0
#define DrawFrameEditorObjectName target_021fe188
#define SetFrameEditorPanelCallback target_021ff044
#define UpdateCounterDisplay target_021ff0c4
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define CountObjectAnimations target_02031408
#define GetObjectAnimationCapacity target_02031200
#define GetObjectAnimationByte16 target_02031458
#define ShowFrameCopyPrompt target_021fda78
#define ConfigureObjectFrameGrid target_021fecd4
#define UpdateEditorCopyCapacity target_021feef0
#define SetControlPositionAndRefresh target_0200ef44
#define GetObjectFrameTileCount target_0203127c
#define SetFrameEditorAnimation target_021fefd0
#define SetGraphicsToolEnabled target_021fefa4
#define CloseControlIfOpen target_0200e4a4
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[], gMessageBank[];
extern int target_021a2c64, target_021a2ba0, target_020c94f4[];
int GetObjectFrameTileCount(u8 *, int), GetObjectAnimationByte(u8 *, int),
    GetFreeObjectTileCount(u8 *);
u8 *GetMessageString(u8 *, int);
void PopulateObjectAnimationSelector(u8 *, int, int), RenderResizedAnimationFrames(u8 *, int, int, int),
    ShowObjectAnimationFrames(u8 *, int), DrawFrameEditorObjectName(u8 *),
    SetFrameEditorAnimation(u8 *, int, int), SetFrameEditorPanelCallback(u8 *, int, int, int),
    UpdateCounterDisplay(u8 *, int, int, int, int), SetObjectCapacitySprite_021ff348(u8 *, int),
    SetGraphicsToolEnabled(u8 *, int), CloseControlIfOpen(u8 *),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), SetModeIfChanged(u8 *, u8 *),
    ShowControlWithParams(u8 *, int, int, int, int);
}
extern "C" {
extern int target_021a2ba4;
extern MemberCallbackRecord target_02205524[];
int CountObjectAnimations(u8 *, int), GetObjectAnimationCapacity(u8 *, int, int),
    GetObjectAnimationByte16(u8 *, int, int);
void ShowFrameCopyPrompt(u8 *), ConfigureObjectFrameGrid(u8 *), UpdateEditorCopyCapacity(u8 *),
    SetControlPositionAndRefresh(u8 *, int, int);
}

extern "C" void OpenFrameCopyGrid(u8 *scene) {
  scene[88] &= ~128;
  int frame = *(int *)(scene + 0xfbd0);
  bool first = frame == -1;
  PopulateObjectAnimationSelector(scene, target_021a2ba4, frame);
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int size = GetObjectAnimationByte(*owner, target_021a2ba4);
  *(int *)(scene + 0xfbd4) = target_021a2ba4;
  RenderResizedAnimationFrames(scene, size, 0, 0);
  ShowObjectAnimationFrames(scene, size);
  ShowFrameCopyPrompt(scene);
  ConfigureObjectFrameGrid(scene);
  UpdateEditorCopyCapacity(scene);
  if (CountObjectAnimations(*owner, target_021a2c64) == 1) {
    int remaining = GetFreeObjectTileCount(*owner);
    SetObjectCapacitySprite_021ff348(scene, remaining + GetObjectAnimationCapacity(*owner, target_021a2c64,
                                                       target_021a2ba0));
  }
  if (first) {
    int n = GetObjectAnimationByte16(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0));
    DrawFrameEditorObjectName(scene);
    SetFrameEditorPanelCallback(scene, 20, 1, n >= 1 ? 1 : 0);
    UpdateCounterDisplay(scene, 20, 1, n >= 1 ? 1 : 0, 1);
  }
  MoveWidgetToAbsolutePositionAlt(scene + 0xa918, 8, 0, 8, 4);
  SetControlPositionAndRefresh(scene + 0x35b0, 30, 23);
  {
    MemberCallbackRecord cb = target_02205524[7];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 12748) = cb;
  }
  {
    MemberCallbackRecord cb = target_02205524[64];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 13484) = cb;
  }
  SetModeIfChanged(scene + 0x22e4, GetMessageString(gMessageBank, 0x110002));
}
