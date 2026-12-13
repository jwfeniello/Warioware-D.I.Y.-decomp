/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartLengthPreview ov012_021e2da4_usa_AnimateCreationModePanels
#define SetControlPositionAndRefresh target_0200ef44
#define RestartControlAnimation target_0200f274
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define LoadTileResourceAt target_02008fac
#define CopyTilemap target_02008fe0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/microgame_maker.h"
extern "C" {
/* data_021ea1a8: per game length, the frames of the length preview's
 * animation (15 more than RestartControlAnimation is given). */
extern int target_021ea1a8[];
extern MemberCallbackRecord gMakerCallbacks[];
void LoadTileResourceAt(u8 *, int, u8 *), CopyTilemap(u8 *, int, int, u8 *),
    SetControlVisibility(u8 *, int), SetControlPositionAndRefresh(u8 *, int, int),
    SetSpriteAnimationIndex(u8 *, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    RestartControlAnimation(u8 *, u16);
}
struct Panel {
  virtual void method0();
  virtual void method1();
  virtual void method2();
  virtual void update(int);
};
/* Callback table entry run when the length picker's animation ends. */
#define CALLBACK_LENGTH_PREVIEW_DONE 68
#define PREVIEW_SPRITE 199

/* Starts the preview of the game length chosen: loads the panel tilemap
 * into sub BG0 and tilemap2758 into sub BG2, shows the short or the long
 * preview, puts the first sprite of both at (80, 104) and scrolls the
 * previews left (the short one 480 pixels in 240 frames, the long one 960
 * in 480), then runs the length picker's animation for the length's time
 * with callback CALLBACK_LENGTH_PREVIEW_DONE at its end. */
extern "C" void StartLengthPreview(MicrogameMaker *scene) {
  LoadTileResourceAt((u8 *)&gSubBg0, 0, (u8 *)&scene->panelTilemap);
  CopyTilemap((u8 *)&gSubBg2, 4, 4, (u8 *)&scene->tilemap2758);
  SetControlVisibility((u8 *)&scene->shortPreviewList, scene->lengthChoice == MAKER_LENGTH_SHORT);
  SetControlVisibility((u8 *)&scene->longPreviewList, scene->lengthChoice == MAKER_LENGTH_LONG);
  scene->shortPreview[0].unknown08 = 0;
  SetControlPositionAndRefresh((u8 *)&scene->shortPreview[0], 80, 104);
  SetSpriteAnimationIndex(scene->shortPreview[0].image, PREVIEW_SPRITE);
  ((Panel *)&scene->shortPreview[0])->update(0x4000);
  scene->longPreview[0].unknown08 = 0;
  SetControlPositionAndRefresh((u8 *)&scene->longPreview[0], 80, 104);
  SetSpriteAnimationIndex(scene->longPreview[0].image, PREVIEW_SPRITE);
  ((Panel *)&scene->longPreview[0])->update(0x4000);
  SetControlPositionAndRefresh((u8 *)&scene->shortPreviewList, 0, 0);
  MoveWidgetToAbsolutePositionAlt((u8 *)&scene->shortPreviewList, -480, 0, 240, 1);
  SetControlPositionAndRefresh((u8 *)&scene->longPreviewList, 0, 0);
  MoveWidgetToAbsolutePositionAlt((u8 *)&scene->longPreviewList, -960, 0, 480, 1);
  /* The control at 0x38 (null stays null, as a C++ base class pointer). */
  u8 *owner = (u8 *)scene;
  if (scene)
    owner = (u8 *)scene + 56;
  scene->lengthPicker.receiver = owner;
  RestartControlAnimation((u8 *)&scene->lengthPicker,
                  target_021ea1a8[scene->lengthChoice] - 15);
  MemberCallbackRecord cb = gMakerCallbacks[CALLBACK_LENGTH_PREVIEW_DONE];
  cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->lengthPicker.done = cb;
}
