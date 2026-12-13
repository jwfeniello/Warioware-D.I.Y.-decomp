/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMakerSlotScreen ov008_021e0744_usa_ActivateRecordSlotSelection
#define PlaySoundEffectAlt target_02005bb0
#define gNoCallback target_020bfc00
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define MoveControlToControl target_0200ef78
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
void RestartControlAnimation(SceneList *, int), ShowControlWithParams(SceneFade *, int, int, int, int),
    PlaySoundEffectAlt(u8 *, int), MoveControlToControl(MakerMaticSprite *, MakerMaticSprite *),
    UpdateAnimationTimer(u8 *), SetWidgetPosition(MakerMaticSprite *, int, int),
    PushControlAnimationKeyframe(u8 *, int), SetSpriteAnimationIndex(u8 *, short);
}
#define MAKERMATIC_SOUND_SLOTS_SHOWN 100   /* PlaySoundEffectAlt on sounds[0] */
#define MAKERMATIC_SLOTS_FADE_FRAMES 24

/* Runs after the slot screen's opening animation
 * (MAKERMATIC_CB_SLOTS_OPENED): fades again and, after 24 frames, runs
 * OpenCategoryRecordWhenReady; chooses slot A, puts the slot cursor on
 * it, makes its title bounce and shows the slot label. */
extern "C" void StartMakerSlotScreen(MakerMatic *scene) {
  ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
  PlaySoundEffectAlt(scene->sounds[0], MAKERMATIC_SOUND_SLOTS_SHOWN);
  RestartControlAnimation(&scene->base.control, MAKERMATIC_SLOTS_FADE_FRAMES);
  MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_SHOW_SLOTS);
  scene->base.control.step = gNoCallback;
  gMakerMaticSlot = 0;
  MoveControlToControl(&scene->slots[MAKERMATIC_SLOT_CURSOR], &scene->slots[MAKERMATIC_SLOT_A]);
  for (int i = 0; i < MAKERMATIC_SLOTS; i++) {
    MakerMaticSprite *title = &scene->slots[i + MAKERMATIC_SLOT_TITLE];
    UpdateAnimationTimer(title->motion);
    SetWidgetPosition(title, 0, 0);
  }
  /* The motion is addressed as bytes after the sprite: .motion compiles with
   * the offset folded into the array base. */
  PushControlAnimationKeyframe((u8 *)&scene->slots[gMakerMaticSlot + MAKERMATIC_SLOT_TITLE] + MAKERMATIC_MOTION_OFFSET,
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
