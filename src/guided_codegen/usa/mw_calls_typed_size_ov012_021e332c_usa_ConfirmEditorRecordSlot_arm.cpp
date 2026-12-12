/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmEditorRecordSlot ov012_021e332c_usa_ConfirmEditorRecordSlot
#define gNoCallback target_020bfc00
#define GetFreeObjectTileCount target_0203135c
#define CountObjectArtBlocks target_02031188
#define IsObjectRuleSlotUsed target_02030a34
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ecd00[];
extern u8 *target_021cb850;
int GetFreeObjectTileCount(u8 *), CountObjectArtBlocks(u8 *, int),
    IsObjectRuleSlotUsed(u8 *, int, int);
}

extern "C" void ConfirmEditorRecordSlot(u8 *s, u8 *widget) {
  ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
  u8 **const model = &target_021cb850;
  GetFreeObjectTileCount(*model);
  CountObjectArtBlocks(*model, *(int *)(s + 0x1e800) - 1);
  if (IsObjectRuleSlotUsed(*model, *(int *)(s + 0x1e800) - 1, 0)) {
    ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
    int msg = GetMessageString(gMessageBank, 0xa0008);
    SizePromptToText(s, s + 0x27e4, msg, 608, 1, 11, 12, 20);
    MemberCallbackRecord confirm, cancel;
    cancel = target_021ecd00[140];
    cancel.encodedThisAdjustment -= 112;
    confirm = target_021ecd00[64];
    confirm.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(s, 0, confirm, cancel, gNoCallback, gNoCallback,
                    gNoCallback);
  } else {
    s[0x1e818] = 0;
    *(int *)(s + 0x44d0) = 0;
    MemberCallbackRecord next = target_021ecd00[138];
    next.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x4520) = next;
    s[0x58] |= 128;
  }
}
