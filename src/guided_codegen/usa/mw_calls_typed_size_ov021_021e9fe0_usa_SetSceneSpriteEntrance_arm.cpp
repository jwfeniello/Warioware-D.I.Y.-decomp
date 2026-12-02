
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
struct Sprite {
  u8 pre[0xc8], anim[0x20], sub[0x14];
  int rate;
  u8 rest[0x70];
};
extern "C" {
extern int target_020c0b70, target_021a2c44;
void target_0200aa2c(u8 *, int);
struct Display {
  u8 pad[0x64];
  int a, b, c;
};
extern Display target_020c94f4;
void target_0200ef44(u8 *, int, int), target_0200ea20(u8 *, int),
    target_0200f084(u8 *, int, int, unsigned short, int);
}
extern "C" void ov021_021e9fe0_usa_SetSceneSpriteEntrance(u8 *scene) {
  ((SceneStepObject *)scene)->slot58();
  target_020c94f4.a = 0;
  target_020c94f4.b = 1;
  target_020c94f4.c = 2;
  *(unsigned short *)(scene + 0x44c7c) =
      (*(unsigned short *)(scene + 0x44c7c) & ~0xc00) | 0x400;
  int index = *(int *)(scene + 0x411f4);
  *(short *)(scene + 0x4359c + index * 0x170) = 59 + index * 46;
  *(short *)(scene + 0x4359e + index * 0x170) = 121;
  Sprite *s = ((Sprite *)(scene + 0x43588)) + index;
  target_0200aa2c(s->anim, 14);
  s->rate = (target_020c0b70 << 12) / 120;
  int duration = 2880 / target_020c0b70;
  target_0200aa2c(scene + 0x460f4, 1);
  target_0200ef44(scene + 0x4602c, 384, 90);
  target_0200ea20(scene + 0x4602c, 1);
  target_0200f084(scene + 0x4602c, 128, 90, (unsigned short)duration, 4);
  *(unsigned short *)(scene + 0x46190) =
      (*(unsigned short *)(scene + 0x46190) & ~0xc00) | 0x400;
  scene[0x4619c] = 0;
}
