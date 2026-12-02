
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[], target_021a2b75, target_020c94f4[];
int target_0200c3cc(u8 *, int);
void target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    target_0200ea20(u8 *, int), target_0200ee2c(u8 *, int),
    target_0200f67c(u8 *, int), target_0200e47c(u8 *);
}
extern "C" void ov018_021efd98_usa_ResetSoundPromptControls(u8 *editor) {
  editor[0x58] &= ~128;
  if (target_021a2b75) {
    target_020388fc(editor, editor + 0x2500,
                    target_0200c3cc(target_021a2760, 1441793), 544, 1, 11, 12,
                    20);
  } else {
    target_020388fc(editor, editor + 0x2500,
                    target_0200c3cc(target_021a2760, 1441792), 544, 1, 11, 12,
                    20);
  }
  MemberCallbackRecord p61, p60;
  p60 = target_0220a244[60];
  p60.encodedThisAdjustment -= 112;
  p61 = target_0220a244[61];
  p61.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, p61, p60, target_020bfc00, target_020bfc00,
                  target_020bfc00);
  target_0200ea20(editor + 0xe594, 0);
  *(int *)(target_020c94f4 + 16) = 22;
  target_0200ee2c(editor + 0xc84, 0);
  target_0200ea20(editor + 0xc724, 0);
  target_0200f67c(editor + 0xc894, 64);
  target_0200e47c(editor + 0xc894);
  target_0200ee2c(editor + 0xc894, 0);
  target_0200ea20(editor + 0xc124, 0);
}
