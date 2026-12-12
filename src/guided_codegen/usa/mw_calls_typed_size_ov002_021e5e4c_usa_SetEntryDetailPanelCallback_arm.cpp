/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEntryDetailPanelCallback ov002_021e5e4c_usa_SetEntryDetailPanelCallback
#define ShowEntryScoreDigits target_021eafa8
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define StartWidgetFadeInAnimation target_02042710
#define gScreens target_020c94f4
#define gSaveManager target_021a2d24
#define RefreshMenuPanelEntries target_021e73a0
#define DrawMenuEntryBarChart target_02041490
#define LayoutMenuPanelByMode target_02041bbc
#define StartWidgetFadeOutAnimation target_02042694
#define RefreshMenuStatPanel target_021eae70
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 unused : 4, pending : 1, open : 1, transition : 1, locked : 1;
};
extern "C" {
extern MemberCallbackRecord gNoCallback, target_021ef7c0[];
extern int gScreens[], target_020c0b64;
extern u8 gSaveManager[];
void ShowEntryScoreDigits(u8 *, int), SetControlVisibility(u8 *, int),
    StartWidgetFadeInAnimation(u8 *), RefreshMenuPanelEntries(u8 *),
    DrawMenuEntryBarChart(u8 *, u8 *, void *, int), LayoutMenuPanelByMode(u8 *, int),
    StartWidgetFadeOutAnimation(u8 *), RefreshMenuStatPanel(u8 *, int);
}

extern "C" void SetEntryDetailPanelCallback(u8 *scene,
                                                               int selected) {
  MemberCallbackRecord a, b, a2, b2, callback, pos2;
  if (((Flags *)(scene + 0x2dc52))->open) {
    if (((Flags *)(scene + 0x2dc52))->locked)
      ShowEntryScoreDigits(scene, 0);
    else
      *(MemberCallbackRecord *)(scene + 0x1620c) = gNoCallback;
    if (selected) {
      a = target_021ef7c0[150];
      a.encodedThisAdjustment -= 112;
      callback = a;
    } else {
      b = target_021ef7c0[65];
      b.encodedThisAdjustment -= 112;
      callback = b;
    }
    *(MemberCallbackRecord *)(scene + 0x1739c) = callback;
  } else {
    SetControlVisibility(scene + 0x170e8, 1);
    StartWidgetFadeInAnimation(scene + 0x170e8);
    if (selected) {
      a2 = target_021ef7c0[64];
      a2.encodedThisAdjustment -= 112;
      pos2 = a2;
    } else {
      b2 = target_021ef7c0[63];
      b2.encodedThisAdjustment -= 112;
      pos2 = b2;
    }
    *(MemberCallbackRecord *)(scene + 0x1739c) = pos2;
    ShowEntryScoreDigits(scene, 0);
    scene[0x2dc52] |= 32;
    scene[0x2dc52] &= ~64;
  }
}
