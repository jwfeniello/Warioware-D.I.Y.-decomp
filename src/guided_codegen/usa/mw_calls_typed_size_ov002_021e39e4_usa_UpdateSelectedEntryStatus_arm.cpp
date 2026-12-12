/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSelectedEntryStatus ov002_021e39e4_usa_UpdateSelectedEntryStatus
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define ActivateButtonAndPlaySound target_02037bd4
#define StartCursorTransition target_021e63c8
#define SetItemStatus target_0202a478
#define GetRankedMenuRecord target_021eb42c
#define IsValidArchiveHeader target_0202da58
#define GetItemStatus target_0202a48c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int target_021a2c7c, target_021a2cc0, target_021a2cc4, target_021a2c04;
extern u8 target_021a4d24[], target_021a5d24[], gSaveManager[],
    gSaveManagerHigh[];
extern MemberCallbackRecord target_021ef7c0[];
void ActivateButtonAndPlaySound(u8 *, int, int, int, int),
    StartCursorTransition(u8 *, MemberCallbackRecord, int),
    SetItemStatus(u8 *, int, int, int);
signed char *GetRankedMenuRecord(u8 *, int, int, int);
int IsValidArchiveHeader(u8 *), GetItemStatus(u8 *, int, int);
}

extern "C" void UpdateSelectedEntryStatus(u8 *scene,
                                                             int mode) {
  ActivateButtonAndPlaySound(scene, mode, 0, 1, 0);
  signed char *e =
      GetRankedMenuRecord(scene, target_021a2c7c, target_021a2cc0, target_021a2cc4);
  if (e) {
    u8 *data = gSaveManager + 0x3000;
    if (data && IsValidArchiveHeader(data)) {
      MemberCallbackRecord p = target_021ef7c0[39];
      p.encodedThisAdjustment -= 112;
      StartCursorTransition(scene, p, 0);
      u8 *save = gSaveManager;
      if (e[0] == 1 && GetItemStatus(save, 0, e[1]) != 2) {
        SetItemStatus(save, target_021a2c04, e[1], 2);
        gSaveManagerHigh[0xb08] = 1;
      }
    }
  }
}
