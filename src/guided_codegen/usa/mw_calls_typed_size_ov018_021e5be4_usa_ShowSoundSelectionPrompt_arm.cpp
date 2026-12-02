
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_02207820[];
extern u8 target_021a2760[], *target_021a2c50;
extern int target_021a2bac, target_021a2c48;
extern short target_0220839a[], target_0220839c[];
int target_021ec084(u8 *), target_0200c3cc(u8 *, int);
void target_02037bd4(u8 *, u8 *, int, int, int), target_021eae58(u8 *, int),
    target_02037c78(u8 *, u8 *, int),
    target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    target_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    target_021ea640(u8 *), target_021e6f48(u8 *, int),
    target_0200ef44(u8 *, short, short);
void target_021eb2a8(u8 *);
}
extern "C" void ov018_021e5be4_usa_ShowSoundSelectionPrompt(u8 *editor,
                                                            u8 *control) {
  if (target_021ec084(editor))
    return;
  *(MemberCallbackRecord *)(editor + 0x94) = target_020bfc00;
  target_02037bd4(editor, control, 0, 0, 0);
  target_021eae58(editor, 1);
  int selection =
      (target_021a2c50 + target_021a2bac * 0x114 + target_021a2c48)[263] + 2;
  target_02037c78(editor, editor + 132148 + selection * 0x170, 0);
  *(int *)(editor + 0x2b76c) =
      (target_021a2c50 + target_021a2bac * 0x114 + target_021a2c48)[263];
  target_02038880(editor, 6, 4, 20, 16, 8, 6, 16, 2, editor + 0x24fc,
                  target_0200c3cc(target_021a2760, 1179659), 768, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p1, p0;
  p0 = target_02207820[90];
  p0.encodedThisAdjustment -= 112;
  p1 = target_02207820[44];
  p1.encodedThisAdjustment -= 112;
  target_0203812c(editor, editor + 131932, p1, p0, target_020bfc00,
                  target_020bfc00);
  target_021ea640(editor);
  target_021e6f48(editor, 1);
  editor[0x441c] &= ~128;
  target_0200ef44(editor + 134724, target_0220839a[selection * 32],
                  target_0220839c[selection * 32]);
  target_021eb2a8(editor);
}
