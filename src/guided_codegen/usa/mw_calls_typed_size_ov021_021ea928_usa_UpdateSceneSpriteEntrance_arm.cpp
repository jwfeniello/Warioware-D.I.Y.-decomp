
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
int target_02088938(u8 *);
void target_021ece3c(u8 *);
}
extern "C" void ov021_021ea928_usa_UpdateSceneSpriteEntrance(u8 *scene,
                                                             int time) {
  int frame = time >> 12;
  ((SceneStepObject *)scene)->slot61(time);
  if (target_02088938(
          ((Sprite *)(scene + 0x43588))[*(int *)(scene + 0x411f4)].sub) == 6 &&
      *(short *)(scene + 0x436c8 + *(int *)(scene + 0x411f4) * 0x170) == 14) {
    for (int i = 0; i < target_021a2c44; ++i) {
      Sprite *s = ((Sprite *)(scene + 0x43588)) + i;
      target_0200aa2c(s->anim, 11);
      s->rate = (target_020c0b70 << 12) / 120;
    }
  }
  if (!scene[0x4619c] && frame >= 105 - 2880 / target_020c0b70)
    target_021ece3c(scene);
}
