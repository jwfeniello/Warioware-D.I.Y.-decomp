#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02205fa0[];
extern MemberCallbackRecord target_02206028[];
int target_021fc6c4(u8 *);
void target_021fcb2c(u8 *, int, u8 *, u8 *);
int target_02200620(u8 *, MemberCallbackRecord, MemberCallbackRecord);
void target_02202a14(u8 *, int);
}
extern "C" void ov005_021f654c_usa_SetupScenePrompt(u8 *editor) {
  if (target_021fc6c4(editor) != 0)
    return;
  if (target_02200620(editor, target_02206028[0], target_02205fa0[40]) != 0)
    return;
  target_02202a14(editor, 0);
  target_021fcb2c(editor, target_0200c3cc(target_021a2760, 458898),
                  editor + 0x28610, editor + 0x28b4c);
  MemberCallbackRecord pos0, pos1;
  pos1 = target_02205fa0[81];
  pos1.encodedThisAdjustment -= 112;
  pos0 = target_02205fa0[56];
  pos0.encodedThisAdjustment -= 112;
  target_02038290(editor, editor + 0x28610, pos0, pos1, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
