/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowShopSlotConfirmation ov002_021e3b98_usa_ShowShopSlotConfirmation
#define gNoCallback target_020bfc00
#define HasNonEmptyShopSlotEntry target_021e97a4
#define IsValidSlotIndex target_021de4e0
#define IsValidArchiveHeader target_0202da58
#define RefreshShopButtons target_020402d4
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ef7c0[];
extern int target_021a2cc4, target_021a2c04;
extern u8 target_021a5d24[];
int HasNonEmptyShopSlotEntry(u8 *, int), IsValidSlotIndex(int), IsValidArchiveHeader(u8 *);
void RefreshShopButtons(u8 *);
}

extern "C" void ShowShopSlotConfirmation(u8 *s, u8 *w) {
  int slot = target_021a2cc4;
  if (slot < 0 || slot >= 22 || !HasNonEmptyShopSlotEntry(s, slot) ||
      IsValidSlotIndex(target_021a2cc4))
    return;
  ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  int msg = GetMessageString(gMessageBank, 0x50064);
  SizePromptToText(s, s + 0x273c, msg, 768, 1, 11, 12, 20);
  MemberCallbackRecord cb = target_021ef7c0[92];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(s, 0, cb, gNoCallback, gNoCallback, gNoCallback,
                  gNoCallback);
}
