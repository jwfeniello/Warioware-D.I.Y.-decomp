/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenObjectFrameEditor ov017_021f8a0c_usa_OpenObjectFrameEditor
#define gMessageBank target_021a2760
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte target_02030fec
#define GetFreeObjectTileCount target_0203135c
#define GetMessageString target_0200c3cc
#define PopulateObjectAnimationSelector target_021fd148
#define RenderResizedAnimationFrames target_021fdd2c
#define ShowObjectAnimationFrames target_021ff4e0
#define DrawFrameEditorObjectName target_021fe188
#define SetFrameEditorAnimation target_021fefd0
#define SetFrameEditorPanelCallback target_021ff044
#define UpdateCounterDisplay target_021ff0c4
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define SetGraphicsToolEnabled target_021fefa4
#define CloseControlIfOpen target_0200e4a4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define ShowControlWithParams target_02012198
/* NAMES END */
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

extern "C" void OpenObjectFrameEditor(u8 *scene) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  scene[88] &= ~128;
  *(int *)(scene + 0xfbcc) = GetObjectFrameTileCount(*owner, target_021a2c64);
  PopulateObjectAnimationSelector(scene, target_021a2c64, target_021a2ba0);
  int size = GetObjectAnimationByte(*owner, target_021a2c64);
  *(int *)(scene + 0xfbd4) = target_021a2c64;
  RenderResizedAnimationFrames(scene, size, 0, 0);
  ShowObjectAnimationFrames(scene, size);
  DrawFrameEditorObjectName(scene);
  SetFrameEditorAnimation(scene, 1, 0);
  SetFrameEditorPanelCallback(scene, 0, 1, 1);
  UpdateCounterDisplay(scene, 0, 1, 1, 0);
  SetObjectCapacitySprite_021ff348(scene, GetFreeObjectTileCount(*owner));
  SetGraphicsToolEnabled(scene, 0);
  CloseControlIfOpen(scene + 0xc84);
  MoveWidgetToAbsolutePositionAlt(scene + 0xa918, 0, 0, 8, 4);
  SetModeIfChanged(scene + 0x22e4, GetMessageString(gMessageBank, 0x110000));
  if (target_020c94f4[3])
    ShowControlWithParams(scene + 0xf7d8, 1, 16, 1, 1);
}
