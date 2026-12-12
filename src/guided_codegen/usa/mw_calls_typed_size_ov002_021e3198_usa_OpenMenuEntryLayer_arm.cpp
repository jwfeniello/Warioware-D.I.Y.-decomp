/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMenuEntryLayer ov002_021e3198_usa_OpenMenuEntryLayer
#define gScreens target_020c94f4
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTileResourceAt target_02008fac
#define gNoCallback target_020bfc00
#define gBgLayers target_021a0ad0
#define StartMenuZoom target_021eb2c8
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetMenuActionButtons target_021e9c2c
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowMenuEntryControl target_021e647c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int target_021a2bdc, gScreens[];
extern MemberCallbackRecord gNoCallback, target_021ef7c0[];
extern u8 gBgLayers[], target_021a0b0c[], target_021a0af8[];
void QueueCanvasToVramDmaCopy(u8 *, int, int, int, int),
    LoadTileResourceAt(u8 *, int, u8 *), StartMenuZoom(u8 *, int, int, int),
    SetControlVisibility(u8 *, int), SetAnimationActive(u8 *, int),
    SetMenuActionButtons(u8 *, int, int, MemberCallbackRecord),
    ActivateButtonAndPlaySound(u8 *, int, int, int, int), ShowMenuEntryControl(u8 *, int, int),
    RestartControlAnimation(u8 *, int);
}

extern "C" void OpenMenuEntryLayer(u8 *scene, int event) {
  u8 *layer = gBgLayers + 60;
  QueueCanvasToVramDmaCopy(scene + 0x2598 + 40 * target_021a2bdc, 23, 0, 0, 16384);
  QueueCanvasToVramDmaCopy(scene + 0x2598 + 40 * target_021a2bdc, 22, 0, 0, 16384);
  LoadTileResourceAt(layer, 0, scene + 0x26b0 + 20 * target_021a2bdc);
  LoadTileResourceAt(target_021a0af8, 0, layer);
  gScreens[4] &= ~4;
  gScreens[4] |= 8;
  StartMenuZoom(scene, 4096, 2048, 1);
  SetControlVisibility(scene + 0x3e8c, 0);
  SetAnimationActive(scene + 0x1034c, 0);
  SetMenuActionButtons(scene, 1, target_021a2bdc != 3 ? 2 : 3, gNoCallback);
  ActivateButtonAndPlaySound(scene, event, 0, 1, 0);
  ShowMenuEntryControl(scene, 2, 0);
  RestartControlAnimation(scene + 56, 8);
  MemberCallbackRecord callback = target_021ef7c0[101];
  callback.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 236) = callback;
}
