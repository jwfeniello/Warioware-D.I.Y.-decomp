#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2d24[];
extern u8 target_021a5850[];
void target_0202c25c(u8 *);
}
extern "C" void ov001_021dfec4_usa_UpdateSceneControls(u8 *editor) {
  int result20 = target_0200c3cc(target_021a2760, 65542);
  target_020388fc(editor, editor + 0x2618, result20, 512, 1, 11, 12, 20);
  target_02038514(editor, target_020bfc00, target_020bfc00);
  *(int *)(target_021a5850) = (*(int *)(target_021a5850) | 4096);
  target_0202c25c(target_021a2d24);
}
