/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuPanelWhenReady ov002_021e2ee8_usa_RefreshMenuPanelWhenReady
#define SetAnimationActive target_0200ee2c
#define LoadMenuTimingSettings target_021ec7e4
#define CopyRecordPreviewTiles target_02042790
#define IsSaveRecordMatch target_02040094
#define IsValidArchiveHeader target_0202da58
#define GetMenuEntryStatus target_0202a48c
#define CanUseSelectedMenuEntry target_021ec65c
#define ActivateButtonAndPlaySound target_02037bd4
#define StartCursorTransition target_021e63c8
#define SetMenuEntryStatus target_0202a478
#define SaveData target_020401b0
#define IsCurrentEntryFlagSet target_021ec6a8
#define RefreshMenuStatPanel target_021eae70
#define RestartControlAnimation target_0200f274
#define ResetMenuPanelLayout target_0204263c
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
struct Ready {
  u8 rest : 3, ready : 1, more : 4;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2b68;
extern int target_021a2c60;
void LoadMenuTimingSettings(u8 *), CopyRecordPreviewTiles(u8 *, u8 *),
    SetAnimationActive(u8 *, int);
int IsSaveRecordMatch(u8 *, int);
}

extern "C" void RefreshMenuPanelWhenReady(u8 *scene,
                                                             u8 *widget) {
  int count = *(int *)(scene + 0x2dc70);
  if (count || !((Ready *)(scene + 0x2dc52))->ready || !scene[0x12a18]) {
    if (count)
      --*(int *)(scene + 0x2dc70);
    return;
  }
  *(MemberCallbackRecord *)(widget + 92) = target_020bfc00;
  if (target_021a2b68 && !((Flags *)(scene + 0x2dc53))->active)
    LoadMenuTimingSettings(scene);
  if (target_021a2c04 == 0) {
    CopyRecordPreviewTiles(scene + 0x12854, target_021a2d24 + 0x3000);
    if (target_021a2c60 == 1)
      SetAnimationActive(
          scene + 0x10104,
          !IsSaveRecordMatch(scene + 0x18128, *(int *)(scene + 0x21ab8)));
    else
      SetAnimationActive(scene + 0x10104, 1);
  }
}
