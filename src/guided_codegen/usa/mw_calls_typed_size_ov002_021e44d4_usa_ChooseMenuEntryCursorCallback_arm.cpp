/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseMenuEntryCursorCallback ov002_021e44d4_usa_ChooseMenuEntryCursorCallback
#define StartCursorTransition target_021e63c8
#define gSaveManager target_021a2d24
#define IsValidArchiveHeader target_0202da58
#define CanUseSelectedMenuEntry target_021ec65c
#define ActivateButtonAndPlaySound target_02037bd4
#define gSaveManagerHigh target_021cad24
#define GetItemStatus target_0202a48c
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

extern "C" void
ChooseMenuEntryCursorCallback(u8 *scene, int selection) {
  u8 *data = gSaveManager + 0x3000;
  if (data && IsValidArchiveHeader(data) && CanUseSelectedMenuEntry(scene)) {
    ActivateButtonAndPlaySound(scene, selection, 0, 1, 0);
    target_021a2c7c = *(int *)(scene + 0x21ab4);
    target_021a2cc4 = *(int *)(scene + 0x21ab8);
    if (target_021a2b94 == 0 && target_021a2c04 == 1) {
      MemberCallbackRecord p = target_021ef7c0[83];
      p.encodedThisAdjustment -= 112;
      StartCursorTransition(scene, p, 0);
    } else {
      MemberCallbackRecord p = target_021ef7c0[82];
      p.encodedThisAdjustment -= 112;
      StartCursorTransition(scene, p, 0);
    }
  }
}
