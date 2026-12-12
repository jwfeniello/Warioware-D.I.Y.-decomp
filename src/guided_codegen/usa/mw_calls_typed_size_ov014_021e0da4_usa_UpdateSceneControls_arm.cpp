/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0da4 ov014_021e0da4_usa_UpdateSceneControls
#define gNoCallback target_020bfc00
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gBgLayers[];
extern MemberCallbackRecord target_021e2c00[];
void FillTilemapRange(u8 *, unsigned short);
void SetControlVisibility(u8 *, int);
}
extern "C" void UpdateSceneControls_021e0da4(u8 *editor) {
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) & ~128);
  FillTilemapRange(gBgLayers, 0);
  SetControlVisibility(editor + 0x4eac, 0);
  int result60 = GetMessageString(gMessageBank, 1703936);
  SizePromptToText(editor, editor + 0x2604, result60, 640, 1, 11, 12, 20);
  MemberCallbackRecord callback0, callback1;
  callback1 = target_021e2c00[11];
  callback1.encodedThisAdjustment -= 112;
  callback0 = target_021e2c00[28];
  callback0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, callback0, callback1, gNoCallback,
                  gNoCallback, gNoCallback);
}
