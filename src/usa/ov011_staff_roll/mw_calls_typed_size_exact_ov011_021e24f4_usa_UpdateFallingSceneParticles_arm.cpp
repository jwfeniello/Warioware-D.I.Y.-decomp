/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFallingSceneParticles ov011_021e24f4_usa_UpdateFallingSceneParticles
#define ResetFallingSceneParticle target_021e25f4
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
void ResetFallingSceneParticle(StaffRoll *, int);
}
#pragma always_inline on
/* 20.12 product, rounded. */
static inline int FxMul(int a, int b) { return (int)(((long long)a * b + 0x800) >> 12); }

/* Moves the falling sprites by their speed times StaffRoll.speed. One
 * that passes the bottom (y > 520) starts again at the top. Above
 * STAFF_FALL_SCREEN the sprite is on the sub screen, below it on the main
 * screen (its VRAM target), shifted up by 256. */
extern "C" void UpdateFallingSceneParticles(StaffRoll *scene) {
  for (int i = 0; i < STAFF_FALLERS; i++) {
    StaffRoll *at = STAFF_ELEMENT(scene, fallers, i);
    int speed = scene->speed;
    int dy = FxMul(scene->fallers[i].dy, speed);
    int dx = FxMul(scene->fallers[i].dx, speed);
    scene->fallers[i].x += dx;
    scene->fallers[i].y += dy;
    int *fallerX = &at->fallers[0].x;
    int *fallerY = &at->fallers[0].y;
    int x = scene->fallers[i].x >> 12;
    int y = scene->fallers[i].y >> 12;
    if (y > STAFF_FALL_HEIGHT + 8) {
      ResetFallingSceneParticle(scene, i);
      x = *fallerX >> 12;
      y = *fallerY >> 12;
    }
    if (y > STAFF_FALL_SCREEN) {
      scene->fallerSprites[i].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
      scene->fallerSprites[i].x = x;
      scene->fallerSprites[i].y = y - STAFF_FALL_SCREEN;
    } else {
      scene->fallerSprites[i].target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
      scene->fallerSprites[i].x = x;
      scene->fallerSprites[i].y = y;
    }
  }
}
