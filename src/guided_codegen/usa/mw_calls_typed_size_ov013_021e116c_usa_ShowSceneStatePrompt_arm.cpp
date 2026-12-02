#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c24;
void target_021e06a0(u8 *, int);
extern u8 target_021c5d24[];
extern MemberCallbackRecord target_021e3440[];
int target_02032054(u8 *, u8 *);
void target_021e13d8(u8 *);
}

extern "C" void ov013_021e116c_usa_ShowSceneStatePrompt(u8 *editor) {
  target_021e06a0(editor, 0);
  if (target_021a2c24 == 1 || target_02032054(*(u8 **)(target_021cad24 + 0xb2c),
                                              *(u8 **)target_021c5d24)) {
    target_021e13d8(editor);
  } else {
    int resource = target_0200c3cc(target_021a2760, 786437);
    target_020388fc(editor, editor + 0x2500, resource, 512, 1, 11, 12, 20);
    MemberCallbackRecord callback0, callback1;
    callback1 = target_021e3440[10];
    callback1.encodedThisAdjustment -= 112;
    callback0 = target_021e3440[25];
    callback0.encodedThisAdjustment -= 112;
    target_02038290(editor, 0, callback0, callback1, target_020bfc00,
                    target_020bfc00, target_020bfc00);
  }
}
