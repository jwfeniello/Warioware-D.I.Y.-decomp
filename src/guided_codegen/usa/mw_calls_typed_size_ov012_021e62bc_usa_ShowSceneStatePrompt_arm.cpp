#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c24;
void target_021e2acc(u8 *, int);
extern u8 target_021c5d24[];
extern MemberCallbackRecord target_021ecd00[];
int target_020308d8(u8 *, u8 *);
void target_021e662c(u8 *);
}

extern "C" void ov012_021e62bc_usa_ShowSceneStatePrompt(u8 *editor) {
  target_021e2acc(editor, 0);
  if (target_021a2c24 == 1 || target_020308d8(*(u8 **)(target_021cad24 + 0xb2c),
                                              *(u8 **)target_021c5d24)) {
    target_021e662c(editor);
  } else {
    int resource = target_0200c3cc(target_021a2760, 655381);
    target_020388fc(editor, editor + 0x27e4, resource, 608, 1, 11, 12, 20);
    MemberCallbackRecord callback0, callback1;
    callback1 = target_021ecd00[28];
    callback1.encodedThisAdjustment -= 112;
    callback0 = target_021ecd00[8];
    callback0.encodedThisAdjustment -= 112;
    target_02038290(editor, 0, callback0, callback1, target_020bfc00,
                    target_020bfc00, target_020bfc00);
  }
}
