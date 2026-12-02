#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
void target_0200ea20(u8 *, int), target_0200aa2c(u8 *, int);
}
extern "C" void ov017_021e9c0c_usa_ActivateGraphicsTool(u8 *editor,
                                                        u8 *control) {
  if (target_021f4ea4(editor))
    return;
  u8 *context = (u8 *)&target_0219f040;
  target_0208dd2c(*(u8 **)context, 2);
  target_0208dea0(7, *(u8 **)context);
  target_02037bd4(editor, control, 0, 1, 0);
  if (target_021f5f7c(editor))
    return;
  target_021f1dd4(editor);
  target_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  target_021f1a80(editor);
  target_02037cf8(editor, control, 0, 1000);
  editor[0x1cda1] = 1;
  {
    MemberCallbackRecord p = {target_02202600[14].functionAddress,
                              target_02202600[14].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x94) = p;
  }
  target_0200ea20(editor + 0x1cab0, 1);
  target_0200aa2c(editor + 0x1cb78, 105);
  *(short *)(editor + 0x1cc34) = 128;
  *(short *)(editor + 0x1cc36) = 192;
  target_0200ea20(editor + 0x1cc20, 1);
  u8 *owner = editor;
  if (owner)
    owner += 56;
  *(u8 **)(editor + 0x1cc78) = owner;
  {
    MemberCallbackRecord p = {target_02202600[7].functionAddress,
                              target_02202600[7].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x1cc7c) = p;
  }
  target_0200aa2c(editor + 0x1cce8, 105);
}
