/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowShopRecordResult ov002_021e4300_usa_ShowShopRecordResult
#define gNoCallback target_020bfc00
#define IsSaveRecordMatchDefault target_02040060
#define CheckShopRecordAvailable target_02040038
#define DynamicCast target_020b6384
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define ShowShopRecordResultPrompt target_021e4448
#define HasNonEmptyShopSlotEntry target_021e97a4
#define IsValidSlotIndex target_021de4e0
#define IsValidArchiveHeader target_0202da58
#define RefreshShopButtons target_020402d4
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
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
int IsSaveRecordMatchDefault(u8 *), CheckShopRecordAvailable(u8 *);
u8 *DynamicCast(u8 *, u8 *, u8 *, int);
void SetEntryAnimation(u8 *, int, int), PlaySoundEffect(u8 *, int),
    ShowShopRecordResultPrompt(u8 *, u8 *);
}

extern "C" void ShowShopRecordResult(u8 *s, u8 *widget) {
  if (IsSaveRecordMatchDefault(s + 0x18128))
    return;
  u8 *cast = widget;
  if (widget)
    cast = DynamicCast(widget, target_020c0544, target_020c0588, -1);
  SetEntryAnimation(cast, 0, 1);
  if (CheckShopRecordAvailable(s + 0x18128)) {
    PlaySoundEffect(s + 0x120, 7);
    int msg = GetMessageString(gMessageBank, target_021a2c04 + 0x50065);
    SizePromptToText(s, s + 0x273c, msg, 768, 1, 11, 12, 20);
    MemberCallbackRecord cb = target_021ef7c0[35];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(s, 0, cb, gNoCallback, gNoCallback, gNoCallback,
                    gNoCallback);
  } else {
    ShowShopRecordResultPrompt(s, widget);
  }
}
