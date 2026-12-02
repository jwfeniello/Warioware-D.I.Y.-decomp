#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_021b5d24[], target_021a2d24[], target_021c3d24[],
    target_021a2d5f[], target_021b5d6c[];
extern int target_021cb860[];
extern u8 *target_021cb850;
void target_0202be60(u8 *, u8 *, int, int, int), target_0202b2c0(u8 *),
    target_0202b26c(u8 *, u8 *, int);
int target_0202da58(u8 *);
void target_020302c0(u8 *);
void target_0202ea58(u8 *);
void target_0203039c(u8 *, int, int);
void target_0202eed8(u8 *, int, int);
void target_020304f0(u8 *);
void target_02030520(u8 *, int, int);
void target_0203075c(u8 *);
void target_020306b0(u8 *, int, int, int);
void target_02030404(u8 *, int, int, int);
void target_02030688(u8 *);
void target_0203064c(u8 *, int);
void target_020302ec(u8 *);
void target_0202e7e4(u8 *);
void target_02030328(u8 *, int);
void target_020315fc(u8 *, int, int);
}
static inline void copyName(u8 *destination, const u8 *source) {
  if (source) {
    for (int i = 0; i < 19; ++i)
      *destination++ = *source++;
  }
}

extern "C" int main_0204aebc_usa_PrepareScriptSceneData(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 slot = 0, value = 0;
  target_0204c6d4(script, &slot, command + 4);
  target_0204c6d4(script, &value, command + 12);
  if (!script[0xd5]) {
    script[0xd5] = 1;
    u8 *const buffer = target_021b5d24;
    target_021cb860[slot] = value;
    target_0202be60(target_021a2d24, buffer, slot, 3, value);
    if (!target_0202da58(buffer)) {
      target_0202be60(target_021a2d24, buffer, slot, 4, value);
    }
    target_0202b2c0(target_021a2d24);
    target_0202b26c(target_021a2d24, buffer, slot);
    switch (*(int *)(target_021cc990 + 0xd0)) {
    case 0:
      break;
    case 1: {
      target_020302c0(buffer);
      target_0202ea58(buffer);
      break;
    }
    case 2: {
      target_0203039c(buffer, 0, 0);
      target_0202eed8(buffer, 0, 0);
      break;
    }
    case 3: {
      target_020304f0(buffer);
      break;
    }
    case 4: {
      target_02030520(buffer, 0, 1);
      target_0203075c(buffer);
      break;
    }
    case 5: {
      target_020306b0(buffer, 0, 1, 2);
      target_0203075c(buffer);
      break;
    }
    case 7: {
      target_02030404(buffer, 0, 0, 1);
      target_0203039c(buffer, 0, 1);
      target_0202eed8(buffer, 0, 1);
      break;
    }
    case 8: {
      target_0203039c(buffer, 0, 1);
      target_0202eed8(buffer, 0, 1);
      break;
    }
    case 9: {
      target_020304f0(buffer);
      break;
    }
    case 10: {
      target_02030688(buffer);
      target_0203075c(buffer);
      break;
    }
    case 11: {
      target_02030520(buffer, 0, 2);
      target_0203064c(buffer, 1);
      target_0203075c(buffer);
      break;
    }
    case 12: {
      target_02030520(buffer, 0, 2);
      target_02030520(buffer, 1, 1);
      target_0203075c(buffer);
      break;
    }
    case 13: {
      target_02030520(buffer, 1, 1);
      break;
    }
    case 15: {
      *(signed char *)(target_021a2d24 + 0x1a) = -1;
      target_020302c0(buffer);
      target_021c3d24[0x605] = 0;
      target_020302ec(buffer);
      target_020304f0(buffer);
      target_0202e7e4(buffer);
      break;
    }
    case 16: {
      target_02030328(buffer, 0);
      target_02030328(buffer, 1);
      target_02030328(buffer, 2);
      target_0202e7e4(buffer);
      target_021c3d24[0x605] = 1;
      break;
    }
    case 17: {
      target_020304f0(buffer);
      target_02030328(buffer, 2);
      target_0202e7e4(buffer);
      target_021c3d24[0x605] = 1;
      break;
    }
    case 18: {
      target_02030328(buffer, 2);
      target_0202e7e4(buffer);
      target_021c3d24[0x605] = 1;
      break;
    }
    case 19: {
      target_02030328(buffer, 2);
      target_02030520(buffer, 0, 1);
      target_0203064c(buffer, 2);
      target_0203075c(buffer);
      target_020315fc(buffer, 0, 1);
      target_020315fc(buffer, 1, 0);
      break;
    }
    case 20: {
      target_0203075c(buffer);
      target_020315fc(buffer, 0, 2);
      target_020315fc(buffer, 1, 1);
      target_020315fc(buffer, 2, 0);
      break;
    }
    case 21: {
      target_020315fc(buffer, 0, 2);
      target_020315fc(buffer, 1, 1);
      target_020315fc(buffer, 2, 0);
      break;
    }
    case 22: {
      target_0202b2c0(target_021a2d24);
      target_0202be60(target_021a2d24, buffer, slot, 4, value);
      break;
    }
    case 23: {
      target_0202b2c0(target_021a2d24);
      target_0202be60(target_021a2d24, buffer, slot, 4, value);
      break;
    }
    case 67: {
      target_0202b2c0(target_021a2d24);
      target_0202be60(target_021a2d24, buffer, 0, 7, 0);
      target_021b5d24[0x5a] = 0;
      u8 *src = target_021a2d24 + 0x3b;
      u8 *dst = target_021b5d6c;
      if (src)
        for (int i = 0; i < 19; i++)
          *dst++ = *src++;
      break;
    }
    }
  }
  u8 **const out = &target_021cb850;
  u8 *buf = target_021b5d24;
  (*out = buf)[0xa5] = 2;
  script[0xd5] = 0;
  return 0;
}
