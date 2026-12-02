#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02205fa0[];
void target_0200c084(u8 *, int);
void target_0200c250(u8 *, int, int);
void target_021fcb2c(u8 *, int, u8 *, u8 *);
u8 *target_02202524(u8 *, int);
}
extern "C" void ov005_021e6388_usa_SetupScenePrompt(u8 *editor) {
  u8 *selectedResource = target_02202524(editor, *(int *)(editor + 0x25cc));
  if (selectedResource != 0) {
    target_0200c250(editor + 0x28cc8, 11, (int)selectedResource);
    target_0200c084(
        editor + 0x28cc8,
        target_0200c3cc(target_021a2760,
                        (*(u8 *)(editor + 0x25aa) != 0 ? 458895 : 458889)));
    target_021fcb2c(editor, *(int *)(editor + 0x28ccc), editor + 0x28610,
                    editor + 0x28b4c);
    MemberCallbackRecord pos0;
    pos0 = target_02205fa0[6];
    pos0.encodedThisAdjustment -= 112;
    target_02038290(editor, editor + 0x28610, pos0, target_020bfc00,
                    target_020bfc00, target_020bfc00, target_020bfc00);
    *(int *)(editor + 0x2534) = 0;
  }
}
