/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSceneSelectionWidgets ov016_021e2abc_usa_InitializeSceneSelectionWidgets
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define LoadTileResourceAt target_02008fac
#define gBgLayers target_021a0ad0
#define RestartControlAnimation target_0200f274
#define InitializeSelectedSceneRecord target_021e0694
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int gScreens[];
extern u8 target_021a0b20[], gBgLayers[];
extern MemberCallbackRecord target_021e53f0[];
void LoadTileResourceAt(u8 *, int, u8 *), SetControlVisibility(u8 *, int),
    RestartControlAnimation(u8 *, int), InitializeSelectedSceneRecord(u8 *);
}

extern "C" void InitializeSceneSelectionWidgets(u8 *s) {
  gScreens[99] = 1;
  gScreens[69] = 0;
  LoadTileResourceAt(target_021a0b20, 0, s + 0x2538);
  LoadTileResourceAt(gBgLayers, 0, s + 0x25b0);
  SetControlVisibility(s + 0x64b8, 1);
  SetControlVisibility(s + 0x8a58, 1);
  SetControlVisibility(s + 0x8ca0, 0);
  for (int i = 0; i < 9; i++) {
    u8 *widget = s + 0x6590 + i * 0x170;
    SetControlVisibility(widget, 0);
    *(int *)(widget + 0xf4) = 0;
  }
  u8 *widget = s + 0x8b30;
  SetControlVisibility(widget, 0);
  *(int *)(widget + 0xf4) = 0;
  for (int i = 0; i < 2; i++)
    *(int *)(s + i * 0x170 + 0x8e6c) = 0;
  SetControlVisibility(s + 0x9058, 1);
  RestartControlAnimation(s + 0x9058, 30);
  MemberCallbackRecord action = target_021e53f0[27];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x910c) = action;
  s[0xc6dc] = 0;
  InitializeSelectedSceneRecord(s);
}
