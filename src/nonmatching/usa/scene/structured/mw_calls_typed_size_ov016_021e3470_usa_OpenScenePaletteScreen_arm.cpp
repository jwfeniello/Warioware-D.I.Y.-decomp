/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenScenePaletteScreen ov016_021e3470_usa_OpenScenePaletteScreen
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gShipKind target_021a2c90
#define gShipCallbacks target_021e53f0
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
#define SelectShipLogoColor target_021e3684
#define SelectShipLogoStyle target_021e37c4
#define GetMessageString target_0200c3cc
#define gEditLock target_021a2c24
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 enabled : 1, rest : 7;
};
extern "C" {
extern int gScreens[];
extern int gShipKind, target_021e41ec[], gEditLock;
extern short target_021e41a0[];
extern u8 target_021e6108[], gBgLayers[], gMessageBank[];
extern MemberCallbackRecord gShipCallbacks[];
void LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, int, int, int),
    SetSceneControlsVisibility_021e2e78(u8 *), DrawPromptText(u8 *, u8 *, u8 *),
    SetControlVisibility(u8 *, int), CloseControlIfOpen(u8 *), ClearTopScreenTilemap(u8 *),
    SetWidgetListVisibility(u8 *, int), SetAnimationActive(u8 *, int),
    SelectShipLogoColor(u8 *, int), SelectShipLogoStyle(u8 *, int);
u8 *GetMessageString(u8 *, int);
}

extern "C" void OpenScenePaletteScreen(u8 *s) {
  LoadTwoResources(target_021e6108);
  gScreens[78] = (gScreens[78] & ~1) | 8;
  gScreens[4] = (((volatile int *)gScreens)[4] & ~8) | 4;
  int mode = *(volatile int *)&gShipKind;
  LoadScreenTilemap(gBgLayers, target_021e41ec[mode + 6], 0, 0);
  SetSceneControlsVisibility_021e2e78(s);
  DrawPromptText(
      s, s + 0x24e8,
      GetMessageString(gMessageBank, 0x90000 + (gShipKind + 5)));
  CloseControlIfOpen(s + 0xc84);
  ((Flags *)(s + 0xcb0))->enabled = 1;
  ClearTopScreenTilemap(s);
  SetControlVisibility(s + 0x5b40, 1);
  SetWidgetListVisibility(s + 0x5b40, 0);
  SetControlVisibility(s + 0x6068, 1);
  SetControlVisibility(s + 0x61d8, 1);
  SetControlVisibility(s + 0x5618, 1);
  for (int i = 0; i < 3; i++) {
    int shown = i != 0;
    SetControlVisibility(s + 0x56f0 + i * 0x170, shown);
    SetAnimationActive(s + 0x56f0 + i * 0x170, shown);
  }
  SetControlVisibility(s + 0x2628, 1);
  *(short *)(s + 0x263e) = 0;
  for (int i = 0; i < 8; i++) {
    MemberCallbackRecord action;
    action.functionAddress =
        ((volatile MemberCallbackRecord *)gShipCallbacks)[22].functionAddress;
    action.encodedThisAdjustment =
        ((volatile MemberCallbackRecord *)gShipCallbacks)[22]
            .encodedThisAdjustment;
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + i * 0x170 + 0x276c) = action;
  }
  SetControlVisibility(s + 0x3280, 0);
  SetControlVisibility(s + 0x4328, 1);
  SetControlVisibility(s + 0x4f80, 0);
  SelectShipLogoColor(s, *(int *)(s + 0xc6d0));
  SelectShipLogoStyle(s, *(int *)(s + 0xc6d4));
}