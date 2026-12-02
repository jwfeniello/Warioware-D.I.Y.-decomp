
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
extern MemberCallbackRecord target_02207820[];
void target_02037bd4(u8 *, u8 *, int, int, int), target_021ea640(u8 *),
    target_021e6f48(u8 *, int), target_0200ea20(u8 *, int);
}
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_02207820[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" void ov018_021e6170_usa_ConfigureSelectionPrompt(u8 *editor,
                                                            u8 *control) {
  *(MemberCallbackRecord *)(editor + 0x94) = target_020bfc00;
  target_02037bd4(editor, control, 0, 1, 0);
  target_020388fc(editor, editor + 0x24fc,
                  target_0200c3cc(target_021a2760, 0x120000), 768, 1, 11, 12,
                  20);
  target_02038290(editor, 0, panelCallback(85), panelCallback(39),
                  target_020bfc00, target_020bfc00, target_020bfc00);
  if (*(short *)(editor + 0x26c2) != 3)
    target_021ea640(editor);
  target_021e6f48(editor, 1);
  target_0200ea20(editor + 0x4924, 0);
}
