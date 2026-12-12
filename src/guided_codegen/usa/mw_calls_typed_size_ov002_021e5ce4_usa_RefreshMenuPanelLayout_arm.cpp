/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuPanelLayout ov002_021e5ce4_usa_RefreshMenuPanelLayout
#define gScreens target_020c94f4
#define gSaveManager target_021a2d24
#define RefreshMenuPanelEntries target_021e73a0
#define DrawMenuEntryBarChart target_02041490
#define LayoutMenuPanelByMode target_02041bbc
#define StartWidgetFadeOutAnimation target_02042694
#define RefreshMenuStatPanel target_021eae70
#define gNoCallback target_020bfc00
#define ShowEntryScoreDigits target_021eafa8
#define SetControlVisibility target_0200ea20
#define StartWidgetFadeInAnimation target_02042710
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 unused : 4, pending : 1, open : 1, transition : 1, locked : 1;
};
struct Mode {
  u8 active : 1, flip : 1, unused : 6;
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

extern "C" void RefreshMenuPanelLayout(u8 *scene) {
  gScreens[143] = 0;
  if (!((Mode *)(scene + 0x2dc53))->active)
    RefreshMenuPanelEntries(scene);
  if (((Flags *)(scene + 0x2dc52))->pending &&
      ((Mode *)(scene + 0x2dc53))->flip) {
    DrawMenuEntryBarChart(scene + 0x12854, gSaveManager + 0x3000,
                    target_020c0b64 == 4 ? *(void **)(scene + 0x21b08) : 0,
                    *(int *)(scene + 0x2dc48));
    ((Flags *)(scene + 0x2dc52))->pending = 0;
  }
  LayoutMenuPanelByMode(scene + 0x12854, ((Mode *)(scene + 0x2dc53))->flip);
  StartWidgetFadeOutAnimation(scene + 0x12854);
  MemberCallbackRecord p = target_021ef7c0[28];
  p.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x12b08) = p;
  *(short *)(scene + 0x15f0a) = 192 * ((Mode *)(scene + 0x2dc53))->flip;
  *(short *)(scene + 0x1607a) = 192 * ((Mode *)(scene + 0x2dc53))->flip;
  if (!((Flags *)(scene + 0x2dc52))->locked)
    RefreshMenuStatPanel(scene, 1);
  ((Flags *)(scene + 0x2dc52))->open = 0;
  ((Flags *)(scene + 0x2dc52))->transition = 0;
}
