
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_021eca38(u8 *), target_02037c78(u8 *, u8 *, int),
    target_0200ef44(u8 *, short, short),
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
extern "C" void ov017_021ea54c_usa_ConfigureSelectionPrompt(u8 *editor,
                                                            u8 *control) {
  target_021f1dd4(editor);
  target_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  target_02037bd4(editor, control, 0, 1, 0);
  target_02037c78(editor, control, 0);
  *(int *)(editor + 0x1cdb4) = editor[0x1de3c];
  target_02038880(editor, 5, 5, 22, 14, 6, 7, 20, 2, editor + 0x2b00,
                  target_0200c3cc(target_021a2760, 0xe0012), 512, 0, 1, 2, 95,
                  96);
  target_0203812c(editor, editor + 0x11b00, panelCallback(66),
                  panelCallback(136), target_020bfc00, target_020bfc00);
  target_021eca38(editor);
  u8 *button = editor + 0x11bd8 + (editor[0x1de3c] - 1) * 0x170;
  target_0200ef44(editor + 0x12ff8, *(short *)(button + 20),
                  *(short *)(button + 22));
}
