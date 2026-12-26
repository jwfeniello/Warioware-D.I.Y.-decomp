#include "generated/member_callback.h"
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save_access.h"

extern "C" {
extern int gMakerArtItem;
extern MemberCallbackRecord gMakerCallbacks[], gNoCallback;
int CountObjectArtBlocks(u8 *game, int object), GetFreeObjectTileCount(u8 *game);
void PlaySoundEffect(u8 *sound, int id), SetMotionReverse(void *control, int reverse),
    SetControlVisibility(void *control, int visible),
    MoveDisplayObjectTo(void *control, int x, int y, int frames, int mode),
    MoveDisplayObjectToObject(void *control, void *target, int frames, int mode),
    DuplicateMicrogameObject(u8 *game, int from, int to),
    CopyMicrogameObjectRules(u8 *game, int from, int to),
    ShowArtCapacityDigits(MicrogameMaker *, int blocks),
    ShowPreviewCapacityDigits(MicrogameMaker *, int blocks),
    LayoutMakerAnimationPreviews(MicrogameMaker *, int object, int),
    DrawMakerObjectIcons(MicrogameMaker *), RefreshMakerPartButtons(MicrogameMaker *),
    RefreshMakerArtButtons(MicrogameMaker *), DrawGameStartPictures(MicrogameMaker *);
}

/* ShowControlsAndClearCallback, once the art list has slid back. */
#define MAKER_CB_SHOW_ART_CONTROLS 62
#define FRAMES(time) ((time) >> 12)

/* Step of an object copy: counts the free capacity down by the blocks the
 * copied object needs, with a tick for every other one, and half a second
 * after the count copies the art and, if chosen, the AI to the target and
 * brings the normal buttons back. */
extern "C" void StepMakerObjectCopy(MicrogameMaker *scene, MakerWidget *widget) {
  int counted = FRAMES(widget->timer);
  int cost = CountObjectArtBlocks(gSaveManager.EditedGame(), scene->copySourceItem - 1);
  if (counted <= cost && (counted & 1))
    PlaySoundEffect(scene->sound, MAKER_SOUND_COUNT);
  if (counted > cost)
    counted = cost;
  ShowPreviewCapacityDigits(scene, GetFreeObjectTileCount(gSaveManager.EditedGame()) - counted);
  if (widget->timer < ((cost + 30) << 12))
    return;
  MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
  MoveDisplayObjectTo(&scene->artList, 0, 0, 8, 4);
  MemberCallbackRecord done = gMakerCallbacks[MAKER_CB_SHOW_ART_CONTROLS];
  done.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->artList.done = done;
  ShowArtCapacityDigits(scene, GetFreeObjectTileCount(gSaveManager.EditedGame()) - counted);
  DuplicateMicrogameObject(gSaveManager.EditedGame(), scene->copySourceItem - 1, gMakerArtItem - 1);
  if (scene->copyRules)
    CopyMicrogameObjectRules(gSaveManager.EditedGame(), scene->copySourceItem - 1, gMakerArtItem - 1);
  int item = 0;
  do {
    item++;
    MakerWidget *button = &scene->artButtons[item];
    button->attributes &= ~MAKER_PALETTE_MASK;
    button->flags &= ~MAKER_LOCKED;
  } while (item < MAKER_OBJECTS);
  scene->copySourceItem = MAKER_NO_ITEM;
  *(MemberCallbackRecord *)&widget->step = gNoCallback;
  MoveDisplayObjectToObject(&scene->artButtons[ART_BUTTON_COPY_SOURCE], &scene->artButtons[gMakerArtItem], 8, 4);
  LayoutMakerAnimationPreviews(scene, gMakerArtItem - 1, 0);
  SetMotionReverse(&scene->objectNameList, 0);
  SetMotionReverse(&scene->costList, 0);
  DrawMakerObjectIcons(scene);
  RefreshMakerPartButtons(scene);
  RefreshMakerArtButtons(scene);
  scene->tabGroup.flags &= ~MAKER_LOCKED;
  SetControlVisibility(&scene->objectPanel, 1);
  SetControlVisibility(&scene->copyPanel, 0);
  DrawGameStartPictures(scene);
  PlaySoundEffect(scene->sound, MAKER_SOUND_IMPORTED);
}
