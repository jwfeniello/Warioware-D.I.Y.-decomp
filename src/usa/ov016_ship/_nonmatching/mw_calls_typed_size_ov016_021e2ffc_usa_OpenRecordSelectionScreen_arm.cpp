/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenShipPackagePage ov016_021e2ffc_usa_OpenRecordSelectionScreen
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gShipKind target_021a2c90
#define gShipCallbacks target_021e53f0
#define gEditLock target_021a2c24
#define OpenShipPackagePage_data_021e41a0 target_021e41a0
#define str_Menu_Ship target_021e6108
#define gBgLayers target_021a0ad0
#define gMessageBank target_021a2760
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define HideShipLists target_021e2e78
#define DrawPromptText target_02038bbc
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define MapTitleTextToMainBg2 target_02038c68
#define SetWidgetListVisibility target_020116a4
#define SetMotionReverse target_0200ee2c
#define SelectShipColor target_021e3268
#define SelectShipShape target_021e3358
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 enabled : 1, rest : 7;
};
extern "C" {
extern int gScreens[];
extern int gShipKind, target_021e41ec[], gEditLock;
extern short OpenShipPackagePage_data_021e41a0[];
extern u8 str_Menu_Ship[], gBgLayers[], gMessageBank[];
extern MemberCallbackRecord gShipCallbacks[];
void SetRomDirectory(u8 *), LoadScreenTilemap(u8 *, int, int, int),
    HideShipLists(u8 *), DrawPromptText(u8 *, u8 *, u8 *),
    SetControlVisibility(u8 *, int), JumpObjectMotionToForwardEnd(u8 *), MapTitleTextToMainBg2(u8 *),
    SetWidgetListVisibility(u8 *, int), SetMotionReverse(u8 *, int),
    SelectShipColor(u8 *, int), SelectShipShape(u8 *, int);
u8 *GetMessageString(u8 *, int);
}

/* Opens the package page, "Select the cartridge shape and color." ("Select
 * the book color." for a comic, which has no shapes): background, prompt,
 * navigation buttons and the colour and shape rows with the current choices
 * marked. */
extern "C" void OpenShipPackagePage(u8 *s) {
  SetRomDirectory(str_Menu_Ship);
  gScreens[78] = (gScreens[78] & ~1) | 8;
  gScreens[4] = (((volatile int *)gScreens)[4]) | 4;
  int mode = *(volatile int *)&gShipKind;
  LoadScreenTilemap(gBgLayers, target_021e41ec[mode + 3], 0, 0);
  HideShipLists(s);
  DrawPromptText(
      s, s + 0x24e8,
      GetMessageString(gMessageBank, 0x90000 + (gShipKind + 9)));
  SetControlVisibility(s + 0xc84, 1);
  JumpObjectMotionToForwardEnd(s + 0xc84);
  ((Flags *)(s + 0xcb0))->enabled = 1;
  MapTitleTextToMainBg2(s);
  SetControlVisibility(s + 0x5b40, 1);
  SetWidgetListVisibility(s + 0x5b40, 0);
  SetControlVisibility(s + 0x6068, 1);
  SetControlVisibility(s + 0x5618, 1);
  for (int i = 0; i < 3; i++) {
    int shown = i != 1;
    SetControlVisibility(s + 0x56f0 + i * 0x170, shown);
    SetMotionReverse(s + 0x56f0 + i * 0x170, shown);
  }
  SetControlVisibility(s + 0x56f0, gEditLock != 3);
  SetControlVisibility(s + 0x2628, 1);
  *(short *)(s + 0x263e) = OpenShipPackagePage_data_021e41a0[gShipKind];
  for (int i = 0; i < 8; i++) {
    MemberCallbackRecord action;
    action.functionAddress =
        ((volatile MemberCallbackRecord *)gShipCallbacks)[15].functionAddress;
    action.encodedThisAdjustment =
        ((volatile MemberCallbackRecord *)gShipCallbacks)[15]
            .encodedThisAdjustment;
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + i * 0x170 + 0x276c) = action;
  }
  SetControlVisibility(s + 0x3280, 0);
  SetControlVisibility(s + 0x33f0, gShipKind != 2);
  SetControlVisibility(s + 0x41b8, 0);
  SetControlVisibility(s + 0x4048, 0);
  SelectShipColor(s, *(int *)(s + 0xc6c8));
  SelectShipShape(s, *(int *)(s + 0xc6cc));
}