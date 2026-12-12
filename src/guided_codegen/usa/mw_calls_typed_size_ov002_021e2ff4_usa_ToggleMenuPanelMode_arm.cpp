/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleMenuPanelMode ov002_021e2ff4_usa_ToggleMenuPanelMode
#define ActivateButtonAndPlaySound target_02037bd4
#define RefreshMenuStatPanel target_021eae70
#define RestartControlAnimation target_0200f274
#define ResetMenuPanelLayout target_0204263c
#define IsValidArchiveHeader target_0202da58
#define GetMenuEntryStatus target_0202a48c
#define CanUseSelectedMenuEntry target_021ec65c
#define StartCursorTransition target_021e63c8
#define SetMenuEntryStatus target_0202a478
#define SaveData target_020401b0
#define IsCurrentEntryFlagSet target_021ec6a8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern u8 target_021a2d24[], target_021cad24[];
extern int target_021a2c04, target_021a2be0, target_021a2b94, target_021a2c7c,
    target_021a2cc4;
extern MemberCallbackRecord target_021ef7c0[];
int IsValidArchiveHeader(u8 *), GetMenuEntryStatus(u8 *, int, int),
    CanUseSelectedMenuEntry(u8 *);
void ActivateButtonAndPlaySound(u8 *, int, int, int, int),
    StartCursorTransition(u8 *, MemberCallbackRecord, int),
    SetMenuEntryStatus(u8 *, int, int, int), SaveData(u8 *);
}
extern "C" int IsCurrentEntryFlagSet(u8 *);
struct Flags {
  u8 active : 1, flip : 1, other : 6;
};
extern "C" {
void RefreshMenuStatPanel(u8 *, int), RestartControlAnimation(u8 *, int),
    ResetMenuPanelLayout(u8 *);
}
struct PanelScene {
  u8 used[0x2dc53];
  Flags flags;
};

extern "C" void ToggleMenuPanelMode(u8 *scene, int mode) {
  ActivateButtonAndPlaySound(scene, mode, 0, ((Flags *)(scene + 0x2dc53))->flip ? 3 : 1,
                  0);
  ((Flags *)(scene + 0x2dc53))->flip = !((Flags *)(scene + 0x2dc53))->flip;
  if (target_021a2c04 == 0) {
    RefreshMenuStatPanel(scene, 0);
    scene[0x2dc52] |= 32;
    scene[0x2dc52] &= ~64;
  }
  ((Flags *)(scene + 0x2dc53))->active = 1;
  RestartControlAnimation(scene + 0xfebc, 1);
  MemberCallbackRecord p = target_021ef7c0[103];
  p.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0xff70) = p;
  ResetMenuPanelLayout(scene + 0x12854);
}
