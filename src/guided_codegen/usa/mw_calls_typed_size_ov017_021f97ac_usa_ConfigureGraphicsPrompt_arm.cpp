#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2ba4[];
extern u8 target_021cad24[];
extern MemberCallbackRecord target_02205524[];
void target_02005ba4(u8 *, int);
int target_02030b3c(int, int, int);
void target_02038ab8(u8 *, int, u8 *, int);
}
extern "C" void ov017_021f97ac_usa_ConfigureGraphicsPrompt(u8 *editor,
                                                           u8 *control) {
  int selectionState =
      target_02030b3c(*(int *)(target_021cad24 + 0xb2c),
                      *(int *)(target_021a2ba4), *(int *)(editor + 0xfbd0));
  if (selectionState != 0) {
    target_02005ba4(editor + 0x2668, 3);
    int promptText = target_0200c3cc(target_021a2760, 1048581);
    target_020388fc(editor, editor + 0x2618, promptText, 512, 1, 11, 12, 20);
    target_02038514(editor, target_020bfc00, target_020bfc00);
  } else {
    target_02037bd4(editor, control, 0, 1, 0);
    target_02038ab8(editor, 1048580, editor + 0x2618, 512);
    MemberCallbackRecord callback0, callback1, callback2;
    callback2 = target_02205524[72];
    callback2.encodedThisAdjustment -= 112;
    callback1 = target_02205524[73];
    callback1.encodedThisAdjustment -= 112;
    callback0 = target_02205524[74];
    callback0.encodedThisAdjustment -= 112;
    target_02038290(editor, 0, callback0, target_020bfc00, callback1, callback2,
                    target_020bfc00);
  }
}
