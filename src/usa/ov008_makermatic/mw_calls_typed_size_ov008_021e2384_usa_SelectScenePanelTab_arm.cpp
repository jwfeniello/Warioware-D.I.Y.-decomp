/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMakerMaticGameLength ov008_021e2384_usa_SelectScenePanelTab
#define SetControlVisibility target_0200ea20
#define MoveDisplayObjectToObject target_0200f144
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
void MoveDisplayObjectToObject(MakerMaticSprite *, MakerMaticSprite *, int, int), SetControlVisibility(SceneList *, int),
    PlaySoundEffect(u8 *, int);
}

/* Press handler of the two length options: chooses the pressed option
 * (unless chosen already), moves the cursor to it, shows its
 * demonstration, and restarts the length list's timer with
 * MAKERMATIC_CB_LENGTH_BLINK as its step. */
extern "C" void SelectMakerMaticGameLength(MakerMatic *scene, MakerMaticSprite *option) {
  int length = option->id;
  if (scene->length == length)
    return;
  scene->length = length;
  /* The option is addressed from the array as bytes, as the retail code
   * computes it. */
  MoveDisplayObjectToObject(&scene->lengthSprites[MAKERMATIC_LENGTH_CURSOR],
                        (MakerMaticSprite *)((u8 *)scene->lengthSprites + length * MAKERMATIC_SPRITE_SIZE), 8, 4);
  scene->lengthSprites[MAKERMATIC_LENGTH_CURSOR].active = 0;
  SetControlVisibility(&scene->shortList, scene->length == MAKERMATIC_LENGTH_SHORT);
  SetControlVisibility(&scene->longList, scene->length == MAKERMATIC_LENGTH_LONG);
  scene->lengthList.timer = 0;
  MAKERMATIC_SET_CALLBACK(scene->lengthList.step, MAKERMATIC_CB_LENGTH_BLINK);
  PlaySoundEffect(scene->sounds[0], MAKERMATIC_SOUND_LENGTH_TAB);
}
