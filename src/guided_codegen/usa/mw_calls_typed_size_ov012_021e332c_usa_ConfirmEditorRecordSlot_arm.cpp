#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ecd00[];
extern u8 *target_021cb850;
int target_0203135c(u8 *), target_02031188(u8 *, int),
    target_02030a34(u8 *, int, int);
}

extern "C" void ov012_021e332c_usa_ConfirmEditorRecordSlot(u8 *s, u8 *widget) {
  target_02037bd4(s, widget, 0, 1, 0);
  u8 **const model = &target_021cb850;
  target_0203135c(*model);
  target_02031188(*model, *(int *)(s + 0x1e800) - 1);
  if (target_02030a34(*model, *(int *)(s + 0x1e800) - 1, 0)) {
    target_02037bd4(s, widget, 0, 1, 0);
    int msg = target_0200c3cc(target_021a2760, 0xa0008);
    target_020388fc(s, s + 0x27e4, msg, 608, 1, 11, 12, 20);
    MemberCallbackRecord confirm, cancel;
    cancel = target_021ecd00[140];
    cancel.encodedThisAdjustment -= 112;
    confirm = target_021ecd00[64];
    confirm.encodedThisAdjustment -= 112;
    target_02038290(s, 0, confirm, cancel, target_020bfc00, target_020bfc00,
                    target_020bfc00);
  } else {
    s[0x1e818] = 0;
    *(int *)(s + 0x44d0) = 0;
    MemberCallbackRecord next = target_021ecd00[138];
    next.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x4520) = next;
    s[0x58] |= 128;
  }
}
