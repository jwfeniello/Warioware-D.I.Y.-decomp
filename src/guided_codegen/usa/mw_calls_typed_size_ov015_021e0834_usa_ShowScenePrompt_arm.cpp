#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021b5d24[];
extern u8 target_021c5d24[];
extern MemberCallbackRecord target_021e3040[];
int target_020308d8(u8 *, u8 *);
void target_021e0a70(u8 *);
}
extern "C" void ov015_021e0834_usa_ShowScenePrompt(u8 *editor) {
  int sceneState =
      target_020308d8(target_021b5d24, (u8 *)(*(int *)(target_021c5d24)));
  if (sceneState != 0) {
    target_021e0a70(editor);
  } else {
    int resource = target_0200c3cc(target_021a2760, 3407875);
    target_020388fc(editor, editor + 0x12548, resource, 512, 1, 11, 12, 20);
    MemberCallbackRecord callback0, callback1;
    callback1 = target_021e3040[33];
    callback1.encodedThisAdjustment -= 112;
    callback0 = target_021e3040[29];
    callback0.encodedThisAdjustment -= 112;
    target_02038290(editor, 0, callback0, callback1, target_020bfc00,
                    target_020bfc00, target_020bfc00);
  }
}
