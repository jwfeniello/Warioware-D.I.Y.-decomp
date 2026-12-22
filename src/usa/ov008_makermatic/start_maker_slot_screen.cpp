#include "wwdiy/makermatic.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
void StartMotionDelay(SceneList *, int),
    StartDisplayFade(SceneFade *, int, int, int, int),
    PlaceDisplayObjectAt(MakerMaticSprite *, MakerMaticSprite *),
    ClearMotion(u8 *), SetMotionOffset(MakerMaticSprite *, int, int),
    SetMotionHop(u8 *, int), SetSpriteAnimationIndex(u8 *, short);
}
#define MAKERMATIC_SOUND_SLOTS_SHOWN 100   /* StopSoundEffect on sounds[0] */
#define MAKERMATIC_SLOTS_FADE_FRAMES 24

/* Runs after the slot screen's opening animation
 * (MAKERMATIC_CB_SLOTS_OPENED): fades again and, after 24 frames, runs
 * OpenCategoryRecordWhenReady; chooses slot A, puts the slot cursor on
 * it, makes its title bounce and shows the slot label. */
extern "C" void StartMakerSlotScreen(MakerMatic *scene) {
  StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
  StopSoundEffect(scene->sounds[0], MAKERMATIC_SOUND_SLOTS_SHOWN);
  StartMotionDelay(&scene->base.control, MAKERMATIC_SLOTS_FADE_FRAMES);
  MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_SHOW_SLOTS);
  scene->base.control.step = gNoCallback;
  gMakerMaticSlot = 0;
  PlaceDisplayObjectAt(&scene->slots[MAKERMATIC_SLOT_CURSOR], &scene->slots[MAKERMATIC_SLOT_A]);
  for (int i = 0; i < MAKERMATIC_SLOTS; i++) {
    MakerMaticSprite *title = &scene->slots[i + MAKERMATIC_SLOT_TITLE];
    ClearMotion(title->motion);
    SetMotionOffset(title, 0, 0);
  }
  /* The motion is addressed as bytes after the sprite: .motion compiles with
   * the offset folded into the array base. */
  SetMotionHop((u8 *)&scene->slots[gMakerMaticSlot + MAKERMATIC_SLOT_TITLE] + MAKERMATIC_MOTION_OFFSET,
                               MAKERMATIC_TITLE_BOUNCE);
  switch (gMakerMaticKind) {
  case MAKERMATIC_KIND_GAME:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_GAME;
    break;
  case MAKERMATIC_KIND_RECORD:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_RECORD;
    break;
  case MAKERMATIC_KIND_COMIC:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_COMIC;
    break;
  }
  SetSpriteAnimationIndex(scene->slotButtons[MAKERMATIC_SLOT_LABEL].image, gMakerMaticLabel + MAKERMATIC_LABEL_ANIMATION);
}
