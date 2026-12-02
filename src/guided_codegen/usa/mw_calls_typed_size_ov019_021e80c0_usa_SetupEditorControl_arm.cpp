
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_02037bd4(u8 *, int, int, int, int),
    target_02012198(u8 *, int, int, int, int), target_02005bb0(u8 *, int),
    target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord);
int target_0200c3cc(u8 *, int);
extern u8 target_021a2760[], target_021cad24[];
}
extern "C" void ov019_021e80c0_usa_SetupEditorControl(u8 *editor, int mode) {
  target_02037bd4(editor, mode, 0, 1, 0);
  int resource = target_0200c3cc(target_021a2760,
                                 *(int *)(target_021cad24 + 0xb54) + 1310741);
  target_020388fc(editor, editor + 0x299c, resource, 640, 1, 11, 12, 20);
  MemberCallbackRecord p = target_0220b5e0[105];
  p.encodedThisAdjustment -= 112;
  target_02038514(editor, p, target_020bfc00);
}
