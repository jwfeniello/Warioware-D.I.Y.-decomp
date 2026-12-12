/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenRecordSelectionScreen ov016_021e2ffc_usa_OpenRecordSelectionScreen
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gEditLock target_021a2c24
#define gBgLayers target_021a0ad0
#define gMessageBank target_021a2760
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define SetSceneControlsVisibility_021e2e78 target_021e2e78
#define DrawPromptText target_02038bbc
#define CloseControlIfOpen target_0200e4a4
#define ClearTopScreenTilemap target_02038c68
#define SetWidgetListVisibility target_020116a4
#define SetAnimationActive target_0200ee2c
#define UpdateSceneSelectionPalette target_021e3268
#define UpdateSceneSelectionWidget target_021e3358
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 enabled : 1, rest : 7;
};
extern "C" {
extern int gScreens[];
extern int target_021a2c90, target_021e41ec[], gEditLock;
extern short target_021e41a0[];
extern u8 target_021e6108[], gBgLayers[], gMessageBank[];
extern MemberCallbackRecord target_021e53f0[];
void LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, int, int, int),
    SetSceneControlsVisibility_021e2e78(u8 *), DrawPromptText(u8 *, u8 *, u8 *),
    SetControlVisibility(u8 *, int), CloseControlIfOpen(u8 *), ClearTopScreenTilemap(u8 *),
    SetWidgetListVisibility(u8 *, int), SetAnimationActive(u8 *, int),
    UpdateSceneSelectionPalette(u8 *, int), UpdateSceneSelectionWidget(u8 *, int);
u8 *GetMessageString(u8 *, int);
}

extern "C" void OpenRecordSelectionScreen(u8 *s) {
  LoadTwoResources(target_021e6108);
  gScreens[78] = (gScreens[78] & ~1) | 8;
  gScreens[4] = (((volatile int *)gScreens)[4]) | 4;
  int mode = *(volatile int *)&target_021a2c90;
  LoadScreenTilemap(gBgLayers, target_021e41ec[mode + 3], 0, 0);
  SetSceneControlsVisibility_021e2e78(s);
  DrawPromptText(
      s, s + 0x24e8,
      GetMessageString(gMessageBank, 0x90000 + (target_021a2c90 + 9)));
  SetControlVisibility(s + 0xc84, 1);
  CloseControlIfOpen(s + 0xc84);
  ((Flags *)(s + 0xcb0))->enabled = 1;
  ClearTopScreenTilemap(s);
  SetControlVisibility(s + 0x5b40, 1);
  SetWidgetListVisibility(s + 0x5b40, 0);
  SetControlVisibility(s + 0x6068, 1);
  SetControlVisibility(s + 0x5618, 1);
  for (int i = 0; i < 3; i++) {
    int shown = i != 1;
    SetControlVisibility(s + 0x56f0 + i * 0x170, shown);
    SetAnimationActive(s + 0x56f0 + i * 0x170, shown);
  }
  SetControlVisibility(s + 0x56f0, gEditLock != 3);
  SetControlVisibility(s + 0x2628, 1);
  *(short *)(s + 0x263e) = target_021e41a0[target_021a2c90];
  for (int i = 0; i < 8; i++) {
    MemberCallbackRecord action;
    action.functionAddress =
        ((volatile MemberCallbackRecord *)target_021e53f0)[15].functionAddress;
    action.encodedThisAdjustment =
        ((volatile MemberCallbackRecord *)target_021e53f0)[15]
            .encodedThisAdjustment;
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + i * 0x170 + 0x276c) = action;
  }
  SetControlVisibility(s + 0x3280, 0);
  SetControlVisibility(s + 0x33f0, target_021a2c90 != 2);
  SetControlVisibility(s + 0x41b8, 0);
  SetControlVisibility(s + 0x4048, 0);
  UpdateSceneSelectionPalette(s, *(int *)(s + 0xc6c8));
  UpdateSceneSelectionWidget(s, *(int *)(s + 0xc6cc));
}