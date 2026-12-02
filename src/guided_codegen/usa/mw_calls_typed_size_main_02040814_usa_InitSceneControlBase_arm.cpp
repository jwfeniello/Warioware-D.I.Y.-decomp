#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_020c209c[];
extern MemberCallbackRecord target_020bfc00;
void target_0200fe84(u8 *), target_02007930(u8 *), target_01ff81c4(u8 *),
    target_02008c18(u8 *);
}

extern "C" u8 *main_02040814_usa_InitSceneControlBase(u8 *control) {
  target_0200fe84(control);
  *(u8 **)control = target_020c209c;
  target_02007930(control + 0xdc);
  target_01ff81c4(control + 0xe8);
  target_01ff81c4(control + 0x110);
  target_01ff81c4(control + 0x138);
  target_01ff81c4(control + 0x160);
  target_02008c18(control + 0x188);
  target_02008c18(control + 0x19c);
  *(int *)(control + 0xd8) = 0;
  *(int *)(control + 0x1b0) = 0;
  *(int *)(control + 0x1b4) = 0;
  *(int *)(control + 0x1b8) = 255;
  *(int *)(control + 0x1bc) = 0;
  *(int *)(control + 0x1c0) = 192;
  control[0x1c4] = 0;
  control[0x1c5] = 0;
  control[0x1c6] = 0;
  *(int *)(control + 0x1c8) = 0;
  *(int *)(control + 0x1cc) = 2;
  control[0x1d0] = 0;
  control[0x1d1] = 0;
  control[0x1d2] = 0;
  control[0x1d3] = 0;
  *(int *)(control + 0x220) = 0;
  *(int *)(control + 0x224) = 0;
  *(int *)(control + 0x228) = 0;
  *(int *)(control + 0x22c) = 0;
  *(int *)(control + 0x230) = 0;
  for (int i = 0; i < 15; i++)
    *(int *)(control + i * 4 + 0x234) = 0;
  for (int i = 0; i < 6; i++)
    *(int *)(control + i * 4 + 0x270) = 0;
  for (int i = 0; i < 3; i++)
    *(int *)(control + i * 4 + 0x288) = 0;
  for (int i = 0; i < 6; i++)
    *(int *)(control + i * 4 + 0x294) = 0;
  *(int *)(control + 0x2ac) = 0;
  *(int *)(control + 0x2b0) = 0;
  *(MemberCallbackRecord *)(control + 0x2b4) = target_020bfc00;
  return control;
}
