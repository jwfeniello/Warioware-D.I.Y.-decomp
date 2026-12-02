#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" {
extern ScenePoint target_020bfc00;
extern u8 target_021a2760[];
extern char target_021e8074[];
extern unsigned short *target_021a2c6c;
char *target_0200c3cc(u8 *, int);
void target_0200ea20(u8 *, int), target_020b68d0(char *, int),
    target_020ab084(char *, char *, int),
    target_020123a0(u8 *, int, int, int, int, int, int, int, int, char *, int,
                    u8 *, int, int, int);
}
extern "C" void ov020_021e269c_usa_ShowRoundScores(SceneStepObject *obj) {
  char text[8];
  u8 *self = (u8 *)obj;
  if (self[0x411d8]) {
    obj->slot78();
    return;
  }
  int previous = (*(int *)(self + 0x411e4)),
      limit = (*(int *)(self + 0x41200)) + 480;
  (*(int *)(self + 0x411e4)) += 4096;
  obj->slot71((*(int *)(self + 0x411e4)) -
              (((*(int *)(self + 0x41200)) + 240) << 12));
  if ((*(int *)(self + 0x411e4)) < (limit << 12) || previous >= (limit << 12))
    return;
  (*(int *)(self + 0x411e4)) = 0;
  *(ScenePoint *)(self + 0x2b18) = target_020bfc00;
  {
    ScenePoint p = {target_021e77e0.positions[27].x,
                    target_021e77e0.positions[27].y - 112};
    *(ScenePoint *)(self + 0x2760) = p;
  }
  target_0200ea20(self + 0x6c84, 1);
  target_020123a0(self + 0xcc38, *(int *)(self + 0x24e0), 640, 2, 15, 0, 16, 32,
                  32, target_0200c3cc(target_021a2760, 20), 1, self + 0x41218,
                  9, 2, 1);
  target_020123a0(self + 0xcfa8, *(int *)(self + 0x24e0), 640, 17, 15, 0, 16,
                  16, 16, target_0200c3cc(target_021a2760, 22), 1,
                  self + 0x41224, 5, 0, 1);
  target_020b68d0(text, 8);
  target_020ab084(
      text, target_021e8074,
      ((*(int *)(self + 0x411f8)) > 999 ? 999 : (*(int *)(self + 0x411f8))));
  target_020123a0(self + 0xd318, *(int *)(self + 0x24e0), 640, 10, 15, 0, 16,
                  32, 32, text, 1, self + 0x41218, 5, 1, 1);
  if (target_021a2c6c) {
    int third = self[0x41208] &&
                target_021a2c6c[2] == ((*(int *)(self + 0x411f8)) > 999
                                           ? 999
                                           : (*(int *)(self + 0x411f8)));
    int second = (self[0x41208] &&
                  target_021a2c6c[2] != ((*(int *)(self + 0x411f8)) > 999
                                             ? 999
                                             : (*(int *)(self + 0x411f8)))) &&
                 target_021a2c6c[1] == ((*(int *)(self + 0x411f8)) > 999
                                            ? 999
                                            : (*(int *)(self + 0x411f8)));
    int first = ((self[0x41208] &&
                  target_021a2c6c[2] != ((*(int *)(self + 0x411f8)) > 999
                                             ? 999
                                             : (*(int *)(self + 0x411f8)))) &&
                 target_021a2c6c[1] != ((*(int *)(self + 0x411f8)) > 999
                                            ? 999
                                            : (*(int *)(self + 0x411f8)))) &&
                target_021a2c6c[0] == ((*(int *)(self + 0x411f8)) > 999
                                           ? 999
                                           : (*(int *)(self + 0x411f8)));
    target_020123a0(self + 0xcb5c, *(int *)(self + 0x24e0), 640, 13, 15, 0, 32,
                    16, 16, target_0200c3cc(target_021a2760, 21), 1,
                    self + 0x41224, 9, 2, 1);
    target_020123a0(self + 0xcd14, *(int *)(self + 0x24e0), 640, 22, 15, 0, 32,
                    16, 16, target_0200c3cc(target_021a2760, 23), 1,
                    self + 0x41224, first ? 5 : 9, 2, 1);
    target_020123a0(self + 0xcdf0, *(int *)(self + 0x24e0), 640, 28, 15, 0, 32,
                    16, 16, target_0200c3cc(target_021a2760, 24), 1,
                    self + 0x41224, second ? 5 : 9, 2, 1);
    target_020123a0(self + 0xcecc, *(int *)(self + 0x24e0), 640, 34, 15, 0, 32,
                    16, 16, target_0200c3cc(target_021a2760, 25), 1,
                    self + 0x41224, third ? 5 : 9, 2, 1);
    *(int *)(self + 0xcdec) = first ? 1 : 0;
    *(int *)(self + 0xcec8) = second ? 1 : 0;
    *(int *)(self + 0xcfa4) = third ? 1 : 0;
    target_020ab084(text, target_021e8074, target_021a2c6c[0]);
    target_020123a0(self + 0xd084, *(int *)(self + 0x24e0), 640, 2, 15, 0, 32,
                    32, 32, text, 0, self + 0x41218, first ? 5 : 9, 1, 1);
    target_020ab084(text, target_021e8074, target_021a2c6c[1]);
    target_020123a0(self + 0xd160, *(int *)(self + 0x24e0), 640, 5, 15, 0, 32,
                    32, 32, text, 0, self + 0x41218, second ? 5 : 9, 1, 1);
    target_020ab084(text, target_021e8074, target_021a2c6c[2]);
    target_020123a0(self + 0xd23c, *(int *)(self + 0x24e0), 640, 8, 15, 0, 32,
                    32, 32, text, 0, self + 0x41218, third ? 5 : 9, 1, 1);
    *(int *)(self + 0xd15c) = first ? 1 : 0;
    *(int *)(self + 0xd238) = second ? 1 : 0;
    *(int *)(self + 0xd314) = third ? 1 : 0;
  }
  obj->slot72();
}
