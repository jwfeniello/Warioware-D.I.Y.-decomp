#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2c34[];
extern MemberCallbackRecord target_021e5540[];
}
extern "C" void ov008_021e1534_usa_SetupPrompt(u8 *editor, u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_020388fc(editor, editor + 0x2262c,
                  target_0200c3cc(target_021a2760,
                                  ((*(int *)(target_021a2c34) + 5) + 196608)),
                  640, 1, 11, 12, 20);
  MemberCallbackRecord pos0;
  pos0 = target_021e5540[33];
  pos0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, pos0, target_020bfc00, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
