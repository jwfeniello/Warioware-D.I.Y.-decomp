
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
void target_02203818(u8 *), target_0200e360(u8 *), target_021e31d0(u8 *, int);
}
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_0220b5e0[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" void ov019_02202ad0_usa_ConfigureSelectionPrompt(u8 *editor) {
  target_02203818(editor);
  editor[0x2f44] &= ~1;
  editor[0x4084] &= ~1;
  editor[0x41f4] &= ~1;
  editor[0x4364] &= ~1;
  editor[0x44d4] &= ~1;
  target_0200e360(editor + 0x4058);
  editor[0x58] &= ~0x80;
  target_021e31d0(editor, 1);
  target_020388fc(editor, editor + 0x29c4,
                  target_0200c3cc(target_021a2760, 0x140055), 640, 0, 11, 12,
                  20);
  target_02038290(editor, 0, panelCallback(63), panelCallback(62),
                  target_020bfc00, panelCallback(139), panelCallback(60));
}
