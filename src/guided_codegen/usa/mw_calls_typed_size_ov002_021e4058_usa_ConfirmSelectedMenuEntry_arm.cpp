/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmSelectedMenuEntry ov002_021e4058_usa_ConfirmSelectedMenuEntry
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define IsValidArchiveHeader target_0202da58
#define GetItemStatus target_0202a48c
#define CanUseSelectedMenuEntry target_021ec65c
#define ActivateButtonAndPlaySound target_02037bd4
#define StartCursorTransition target_021e63c8
#define SetItemStatus target_0202a478
#define SaveData target_020401b0
#define IsCurrentEntryFlagSet target_021ec6a8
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
extern "C" int IsCurrentEntryFlagSet(u8 *);

extern "C" void ConfirmSelectedMenuEntry(u8 *scene,
                                                            int selection) {
  u8 *data = gSaveManager + 0x3000;
  if (data && IsValidArchiveHeader(data) && CanUseSelectedMenuEntry(scene) &&
      IsCurrentEntryFlagSet(scene)) {
    ActivateButtonAndPlaySound(scene, selection, 0, 1, 0);
    {
      MemberCallbackRecord p = target_021ef7c0[123];
      p.encodedThisAdjustment -= 112;
      StartCursorTransition(scene, p, 0);
    }
    if (target_021a2be0 == 1 &&
        GetItemStatus(*(u8 **)(scene + 0x21b08), target_021a2c04,
                        *(int *)(scene + 0x21ab8)) != 2) {
      SetItemStatus(*(u8 **)(scene + 0x21b08), target_021a2c04,
                      *(int *)(scene + 0x21ab8), 2);
      gSaveManagerHigh[0xb08] = 1;
    }
    SaveData(scene + 0x18128);
  }
}
