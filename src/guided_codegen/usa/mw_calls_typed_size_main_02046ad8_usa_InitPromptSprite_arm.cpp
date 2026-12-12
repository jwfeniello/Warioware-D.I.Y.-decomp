/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitPromptSprite main_02046ad8_usa_InitPromptSprite
#define gNoCallback target_020bfc00
#define ConstructImageBuffer target_01ff81c4
#define InitSoundHandle target_02005b54
#define ConstructMenuControlBase target_0200fe84
#define ConstructPromptSprite target_02039e10
/* NAMES END */
typedef unsigned char u8;
struct TextFlags {
  u8 a : 1, b : 1, c : 1, d : 1, e : 1, reserved : 3;
};
extern "C" void ConstructImageBuffer(u8 *), InitSoundHandle(u8 *);
#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern u8 target_020c2860[];
extern MemberCallbackRecord gNoCallback;
void ConstructMenuControlBase(u8 *), ConstructPromptSprite(u8 *);
}

extern "C" u8 *InitPromptSprite(u8 *self) {
  ConstructMenuControlBase(self);
  *(u8 **)self = target_020c2860;
  ConstructImageBuffer(self + 0xe8);
  ConstructPromptSprite(self + 0x150);
  InitSoundHandle(self + 0x300);
  self[0xd5] = 1;
  *(short *)(self + 0xda) = 0;
  *(int *)(self + 0x110) = 0;
  *(short *)(self + 0xd8) = 0;
  *(int *)(self + 0x114) = 0;
  *(int *)(self + 0x118) = 0;
  *(int *)(self + 0x11c) = 0;
  *(int *)(self + 0x120) = 0;
  *(int *)(self + 0x124) = 0;
  for (int i = 0; i < 5; ++i) {
    u8 *entry = self + 8 * i;
    *(int *)(entry + 0x128) = 0;
    entry[0x12c] = 0;
    TextFlags &bits = *(TextFlags *)&(self + 0x12d)[8 * i];
    bits.a = 0;
    bits.c = 0;
  }
  self[0xd6] = 255;
  TextFlags &flags = *(TextFlags *)(self + 0xe4);
  flags.a = 0;
  flags.b = 0;
  flags.c = 0;
  flags.d = 0;
  flags.e = 0;
  *(MemberCallbackRecord *)(self + 0x2e8) = gNoCallback;
  *(MemberCallbackRecord *)(self + 0x2e0) = gNoCallback;
  *(MemberCallbackRecord *)(self + 0x2f0) = gNoCallback;
  *(MemberCallbackRecord *)(self + 0x2f8) = gNoCallback;
  *(int *)(self + 0x308) = 0;
  self[0xdc] = 1;
  *(int *)(self + 0xe0) = 1;
  *(short *)(self + 0x14) = 128;
  *(short *)(self + 0x16) = 96;
  *(short *)(self + 0x1a) = 128;
  *(short *)(self + 0x1c) = 96;
  return self;
}
