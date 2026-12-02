
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02037bd4(u8 *, int, int, int, int),
    target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
void target_021e31d0(u8 *, int), target_02005be0(u8 *, int),
    target_02039d3c(u8 *);
}
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_0220b5e0[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" void ov019_021e7f18_usa_SetupPanelPrompt(u8 *editor, int mode) {
  target_02037bd4(editor, mode, 0, 1, 0);
  target_021e31d0(editor, 1);
  target_02005be0(editor + 0x29e0, 0);
  target_020388fc(editor, editor + 0x29b0,
                  target_0200c3cc(target_021a2760, 0x140014), 640, 1, 11, 12,
                  20);
  target_02038290(editor, 0, panelCallback(108), panelCallback(107),
                  target_020bfc00, target_020bfc00, target_020bfc00);
  target_02039d3c(editor);
}
