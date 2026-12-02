
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_021eca38(u8 *), target_0200ea20(u8 *, int),
    target_02037c78(u8 *, u8 *, int), target_0200ef44(u8 *, short, short),
    target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    target_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord);
}
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_02202600[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" void ov017_021ea6e4_usa_ConfigureSelectionPrompt(u8 *editor,
                                                            u8 *control) {
  target_021f1dd4(editor);
  target_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  target_02037bd4(editor, control, 0, *(int *)(editor + 0x1de34) * 2 + 1, 0);
  target_02037c78(editor, editor + 0x13240 + *(int *)(editor + 0x1de34) * 0x170,
                  0);
  *(int *)(editor + 0x1cdb4) = *(int *)(editor + 0x1de34);
  target_02038880(editor, 3, 3, 26, 18, 6, 4, 20, 2, editor + 0x2b00,
                  target_0200c3cc(target_021a2760, 0xe0007), 512, 4, 1, 2, 98,
                  99);
  target_0203812c(editor, editor + 0x13168, panelCallback(57),
                  panelCallback(120), panelCallback(60), target_020bfc00);
  target_0200ea20(editor + 0x13dc0, 0);
  *(MemberCallbackRecord *)(editor + 0x13e64) = target_020bfc00;
  target_0200ea20(editor + 0x13c50, 0);
  *(MemberCallbackRecord *)(editor + 0x13cac) = target_020bfc00;
  target_021eca38(editor);
  u8 *button = editor + 0x13240 + *(int *)(editor + 0x1de34) * 0x170;
  target_0200ef44(editor + 0x13ae0, *(short *)(button + 20),
                  *(short *)(button + 22));
}
