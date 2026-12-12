/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneSpriteEntrance ov021_021ea928_usa_UpdateSceneSpriteEntrance
#define gPlayTempo target_020c0b70
#define gPlayMaxLives target_021a2c44
#define SetSpriteAnimationIndex target_0200aa2c
#define GetSpriteTileIndex target_02088938
#define StartSceneSpriteRandomMove target_021ece3c
/* NAMES END */

#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
struct Sprite {
  u8 pre[0xc8], anim[0x20], sub[0x14];
  int rate;
  u8 rest[0x70];
};
extern "C" {
extern int gPlayTempo, gPlayMaxLives;
void SetSpriteAnimationIndex(u8 *, int);
int GetSpriteTileIndex(u8 *);
void StartSceneSpriteRandomMove(u8 *);
}
extern "C" void UpdateSceneSpriteEntrance(u8 *scene,
                                                             int time) {
  int frame = time >> 12;
  ((SceneStepObject *)scene)->slot61(time);
  if (GetSpriteTileIndex(
          ((Sprite *)(scene + 0x43588))[*(int *)(scene + 0x411f4)].sub) == 6 &&
      *(short *)(scene + 0x436c8 + *(int *)(scene + 0x411f4) * 0x170) == 14) {
    for (int i = 0; i < gPlayMaxLives; ++i) {
      Sprite *s = ((Sprite *)(scene + 0x43588)) + i;
      SetSpriteAnimationIndex(s->anim, 11);
      s->rate = (gPlayTempo << 12) / 120;
    }
  }
  if (!scene[0x4619c] && frame >= 105 - 2880 / gPlayTempo)
    StartSceneSpriteRandomMove(scene);
}
