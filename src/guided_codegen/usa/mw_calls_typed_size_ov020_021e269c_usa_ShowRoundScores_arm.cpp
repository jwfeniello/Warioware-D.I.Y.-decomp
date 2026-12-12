/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowRoundScores ov020_021e269c_usa_ShowRoundScores
#define BuildTextGlyphs target_020123a0
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define sprintf target_020ab084
#define SetControlVisibility target_0200ea20
#define MemClear target_020b68d0
/* NAMES END */
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" {
extern ScenePoint target_020bfc00;
extern u8 gMessageBank[];
extern char target_021e8074[];
extern unsigned short *target_021a2c6c;
char *GetMessageString(u8 *, int);
void SetControlVisibility(u8 *, int), MemClear(char *, int),
    sprintf(char *, char *, int),
    BuildTextGlyphs(u8 *, int, int, int, int, int, int, int, int, char *, int,
                    u8 *, int, int, int);
}
extern "C" void ShowRoundScores(SceneStepObject *obj) {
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
  SetControlVisibility(self + 0x6c84, 1);
  BuildTextGlyphs(self + 0xcc38, *(int *)(self + 0x24e0), 640, 2, 15, 0, 16, 32,
                  32, GetMessageString(gMessageBank, 20), 1, self + 0x41218,
                  9, 2, 1);
  BuildTextGlyphs(self + 0xcfa8, *(int *)(self + 0x24e0), 640, 17, 15, 0, 16,
                  16, 16, GetMessageString(gMessageBank, 22), 1,
                  self + 0x41224, 5, 0, 1);
  MemClear(text, 8);
  sprintf(
      text, target_021e8074,
      ((*(int *)(self + 0x411f8)) > 999 ? 999 : (*(int *)(self + 0x411f8))));
  BuildTextGlyphs(self + 0xd318, *(int *)(self + 0x24e0), 640, 10, 15, 0, 16,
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
    BuildTextGlyphs(self + 0xcb5c, *(int *)(self + 0x24e0), 640, 13, 15, 0, 32,
                    16, 16, GetMessageString(gMessageBank, 21), 1,
                    self + 0x41224, 9, 2, 1);
    BuildTextGlyphs(self + 0xcd14, *(int *)(self + 0x24e0), 640, 22, 15, 0, 32,
                    16, 16, GetMessageString(gMessageBank, 23), 1,
                    self + 0x41224, first ? 5 : 9, 2, 1);
    BuildTextGlyphs(self + 0xcdf0, *(int *)(self + 0x24e0), 640, 28, 15, 0, 32,
                    16, 16, GetMessageString(gMessageBank, 24), 1,
                    self + 0x41224, second ? 5 : 9, 2, 1);
    BuildTextGlyphs(self + 0xcecc, *(int *)(self + 0x24e0), 640, 34, 15, 0, 32,
                    16, 16, GetMessageString(gMessageBank, 25), 1,
                    self + 0x41224, third ? 5 : 9, 2, 1);
    *(int *)(self + 0xcdec) = first ? 1 : 0;
    *(int *)(self + 0xcec8) = second ? 1 : 0;
    *(int *)(self + 0xcfa4) = third ? 1 : 0;
    sprintf(text, target_021e8074, target_021a2c6c[0]);
    BuildTextGlyphs(self + 0xd084, *(int *)(self + 0x24e0), 640, 2, 15, 0, 32,
                    32, 32, text, 0, self + 0x41218, first ? 5 : 9, 1, 1);
    sprintf(text, target_021e8074, target_021a2c6c[1]);
    BuildTextGlyphs(self + 0xd160, *(int *)(self + 0x24e0), 640, 5, 15, 0, 32,
                    32, 32, text, 0, self + 0x41218, second ? 5 : 9, 1, 1);
    sprintf(text, target_021e8074, target_021a2c6c[2]);
    BuildTextGlyphs(self + 0xd23c, *(int *)(self + 0x24e0), 640, 8, 15, 0, 32,
                    32, 32, text, 0, self + 0x41218, third ? 5 : 9, 1, 1);
    *(int *)(self + 0xd15c) = first ? 1 : 0;
    *(int *)(self + 0xd238) = second ? 1 : 0;
    *(int *)(self + 0xd314) = third ? 1 : 0;
  }
  obj->slot72();
}
