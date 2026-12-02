
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_02207820[];
extern u8 target_021a2760[], *target_021a2c50;
extern int target_021a2bac, target_021a2c48;
int target_021ec084(u8 *), target_0200c3cc(u8 *, int);
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_02037c78(u8 *, u8 *, int),
    target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    target_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    target_021ea640(u8 *), target_021e6f48(u8 *, int);
void target_021deb10(u8 *);
}
extern "C" void ov018_021e59b0_usa_ShowSoundSelectionPrompt(u8 *editor,
                                                            u8 *control) {
  if (target_021ec084(editor))
    return;
  *(MemberCallbackRecord *)(editor + 0x94) = target_020bfc00;
  target_02037bd4(editor, control, 0, 1, 0);
  *(int *)(editor + 0x2b76c) =
      (target_021a2c50 + target_021a2bac * 0x114 + target_021a2c48)[0x111];
  if (*(int *)(editor + 0x2b76c) > 47)
    *(int *)(editor + 0x2b76c) = 47;
  target_02038880(editor, 1, 0, 30, 21, 7, 1, 18, 2, editor + 0x24e8,
                  target_0200c3cc(target_021a2760,
                                  target_021a2c48 != 4 ? 0x12000a : 0x120009),
                  768, 4, 1, 2, 11, 12);
  MemberCallbackRecord p48, p47, p96, p45;
  p45 = target_02207820[45];
  p45.encodedThisAdjustment -= 112;
  p96 = target_02207820[96];
  p96.encodedThisAdjustment -= 112;
  p47 = target_02207820[47];
  p47.encodedThisAdjustment -= 112;
  p48 = target_02207820[48];
  p48.encodedThisAdjustment -= 112;
  target_0203812c(editor, editor + 0x234b4, p48, p47, p96, p45);
  int selection =
      (target_021a2c50 + target_021a2bac * 0x114 + target_021a2c48)[0x111];
  target_02037c78(editor, control, selection + (target_021a2c48 == 4 ? 48 : 0));
  target_021ea640(editor);
  target_021e6f48(editor, 1);
  editor[0x441c] &= ~128;
  editor[0x2b728] = selection;
  target_021deb10(editor + 0x234b4);
}
