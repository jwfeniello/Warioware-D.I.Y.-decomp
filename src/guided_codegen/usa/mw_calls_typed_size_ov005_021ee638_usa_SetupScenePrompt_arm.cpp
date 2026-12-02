#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2b80[];
extern u8 target_021a2bd0[];
extern MemberCallbackRecord target_02204fa0[];
extern MemberCallbackRecord target_022052c8[];
u8 *target_021ed528(u8 *, int, int);
int target_021fc6c4(u8 *);
void target_021fcb2c(u8 *, int, u8 *, u8 *);
int target_02200620(u8 *, MemberCallbackRecord, MemberCallbackRecord);
}
extern "C" void ov005_021ee638_usa_SetupScenePrompt(u8 *editor) {
  if (target_021fc6c4(editor) != 0)
    return;
  if (target_02200620(editor, target_022052c8[0], target_02204fa0[110]) != 0)
    return;
  u8 *selectedResource = target_021ed528(editor, *(int *)(target_021a2b80),
                                         *(int *)(target_021a2bd0));
  *(int *)(selectedResource + 0x8) = 0;
  target_021fcb2c(editor, target_0200c3cc(target_021a2760, 458816),
                  editor + 0x28610, editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[109];
  pos0.encodedThisAdjustment -= 112;
  target_02038514(editor, pos0, target_020bfc00);
}
