#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c165c[], target_021b5d24[], target_021b5e24[],
    target_021a2d24[];
extern void *target_021cb850;
int target_0202d284(int, int);
void target_0202cfec(void *, int, int, int, int, int, int, int),
    target_0202ed64(void *, int), target_0204c464(),
    target_0202be60(u8 *, u8 *, int, int, int);
extern u8 target_021a2b63;
extern u8 target_021a2b67;
extern u8 target_021a2b68;
extern u8 target_021a2b75;
extern short target_021a2b78;
extern int target_021a2b8c;
extern int target_021a2b94;
extern int target_021a2b98;
extern int target_021a2ba0;
extern int target_021a2bac;
extern int target_021a2bb4;
extern int target_021a2bbc;
extern int target_021a2bc0;
extern int target_021a2bc4;
extern int target_021a2bcc;
extern u8 *target_021a2be8;
extern int target_021a2c24;
extern int target_021a2c38;
extern int target_021a2c40;
extern u8 *target_021a2c50;
extern int target_021a2c60;
extern int target_021a2c64;
extern int target_021a2c68;
extern int target_021a2c84;
extern int target_021a2c88;
extern int target_021a2c8c;
extern int target_021a2c90;
extern int target_021a2c94;
extern int target_021a2ca0;
extern u8 target_020c0b54;
extern u8 target_020c0b55;
extern u8 target_020c0b56;
extern short target_020c0b5c;
extern int target_020c0b60;
extern int target_020c0b6c;
}

extern "C" void
main_0204c030_usa_ConfigureScriptSceneAction(u8 *script, int action, int option,
                                             int value, u8 extra) {
  u8 *scene = *(u8 **)(script + 8);
  if (scene)
    scene = target_020b6384(scene, target_020c0544, target_020c165c, -1);
  if (scene) {
    target_021a2c24 = 3;
    switch (action) {
    case 11:
      target_021a2c94 = option;
      target_020c0b5c = 1;
      target_021a2b78 = 0;
      target_021a2bb4 = 0;
      switch (option) {
      case 1:
        target_021a2bcc = value;
        target_021a2c8c = extra;
        target_021a2c88 = 0;
        break;
      case 2:
        target_021a2c88 = value;
        break;
      case 4:
        target_021a2c24 = 2;
        target_021a2bc4 = 0;
        target_021a2b8c = 0;
        target_021a2c84 = 8;
        target_021a2bc0 = 8;
        target_021a2b63 = 0;
        target_021a2bcc = 0;
        target_021a2c8c = 0;
        target_021a2c88 = 0;
        target_021a2bbc = 0x340006;
        target_020c0b6c = target_0202d284(0, 0);
        {
          void *volatile *manager = &target_021cb850;
          target_0202cfec(*manager, 0, 0, 0, 0, 0, 64, 64);
          target_0202ed64(*manager, 0);
        }
        break;
      }
      break;
    case 14:
      target_021a2c68 = option;
      target_021a2c64 = value;
      target_021a2ba0 = 0;
      target_020c0b5c = 1;
      target_021a2b78 = 0;
      target_021a2bb4 = 0;
      break;
    case 12:
      switch (option) {
      case 0:
        target_021a2be8 = 0;
        target_021a2c50 = 0;
        target_021a2bac = 0;
        target_021a2c40 = 0;
        target_020c0b60 = -1;
        break;
      case 1: {
        u8 *buffer = target_021b5d24;
        u8 *detail = target_021b5e24;
        int second = buffer[0x101];
        int first = detail[0];
        target_021a2be8 = buffer;
        target_021a2c50 = detail;
        target_021a2c40 = first;
        target_020c0b60 = second;
        target_021a2bac = value;
        break;
      }
      }
      break;
    case 10:
      target_020c0b5c = 1;
      target_021a2b78 = 0;
      target_021a2bb4 = 0;
      break;
    case 16:
      target_021a2b75 = 0;
      break;
    case 18:
      target_020c0b5c = 1;
      target_021a2b78 = 0;
      target_021a2bb4 = 0;
      break;
    case 4:
      target_021a2c60 = 0;
      target_021a2b94 = 0;
      target_021a2b98 = 0;
      target_020c0b55 = 1;
      target_021a2b67 = 0;
      target_020c0b56 = 1;
      target_021a2b68 = 0;
      break;
    case 28:
      target_021a2c90 = option;
      target_021a2ca0 = 0;
      target_020c0b54 = 1;
      break;
    case 19:
      switch (option) {
      case 0:
        target_0202be60(target_021a2d24, target_021b5d24, 0, 4, value);
        target_0204c464();
        target_021a2c38 = 6;
        break;
      case 1:
        target_0204c464();
        target_021a2c38 = 11;
        break;
      }
      break;
    }
  }
}
