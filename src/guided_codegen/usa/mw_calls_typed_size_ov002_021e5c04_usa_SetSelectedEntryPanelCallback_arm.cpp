/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSelectedEntryPanelCallback ov002_021e5c04_usa_SetSelectedEntryPanelCallback
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define StartWidgetFadeInAnimation target_02042710
#define RefreshMenuStatPanel target_021eae70
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define IsValidArchiveHeader target_0202da58
#define GetItemStatus target_0202a48c
#define CanUseSelectedMenuEntry target_021ec65c
#define ActivateButtonAndPlaySound target_02037bd4
#define StartCursorTransition target_021e63c8
#define SetItemStatus target_0202a478
#define SaveData target_020401b0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern u8 gSaveManager[], gSaveManagerHigh[];
extern int target_021a2c04, target_021a2be0, target_021a2b94, target_021a2c7c,
    target_021a2cc4;
extern MemberCallbackRecord target_021ef7c0[];
int IsValidArchiveHeader(u8 *), GetItemStatus(u8 *, int, int),
    CanUseSelectedMenuEntry(u8 *);
void ActivateButtonAndPlaySound(u8 *, int, int, int, int),
    StartCursorTransition(u8 *, MemberCallbackRecord, int),
    SetItemStatus(u8 *, int, int, int), SaveData(u8 *);
}
extern "C" {
extern MemberCallbackRecord gNoCallback;
void SetControlVisibility(u8 *, int), StartWidgetFadeInAnimation(u8 *),
    RefreshMenuStatPanel(u8 *, int);
}

extern "C" void SetSelectedEntryPanelCallback(u8 *scene,
                                                                 int selected) {
  *(MemberCallbackRecord *)(scene + 0xff18) = gNoCallback;
  *(MemberCallbackRecord *)(scene + 0xff70) = gNoCallback;
  SetControlVisibility(scene + 0x12854, 1);
  StartWidgetFadeInAnimation(scene + 0x12854);
  MemberCallbackRecord first;
  MemberCallbackRecord second;
  MemberCallbackRecord callback;
  if (selected) {
    first = target_021ef7c0[29];
    first.encodedThisAdjustment -= 112;
    callback = first;
  } else {
    second = target_021ef7c0[67];
    second.encodedThisAdjustment -= 112;
    callback = second;
  }
  *(MemberCallbackRecord *)(scene + 0x12b08) = callback;
  RefreshMenuStatPanel(scene, 0);
  scene[0x2dc52] |= 32;
  scene[0x2dc52] &= ~64;
}
