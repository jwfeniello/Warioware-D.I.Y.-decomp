#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern int target_021a2c88;
int target_021f5de8(u8 *);
void target_02015bb4(u8 *, int);
}
extern "C" void ov017_021e9e80_usa_ActivateGraphicsTool(u8 *editor,
                                                        u8 *control) {
  if (target_021f4ea4(editor))
    return;
  u8 *context = (u8 *)&target_0219f040;
  target_0208dd2c(*(u8 **)context, 2);
  target_0208dea0(9, *(u8 **)context);
  target_02037bd4(editor, control, 0, 1, 0);
  if (target_021f5f7c(editor))
    return;
  target_021f1dd4(editor);
  target_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  target_021f1a80(editor);
  target_02037cf8(editor, control, 0, 1000);
  editor[0x1cda1] = 1;
  int value = target_021f5de8(editor);
  target_02015bb4(editor + 0x1ce40 + target_021a2c88 * 256 +
                      *(int *)(editor + 0x1dd40) * 128,
                  value);
  {
    MemberCallbackRecord p = {target_02202600[15].functionAddress,
                              target_02202600[15].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x94) = p;
  }
}
